#include "vtcore.h"
#include "WatchedImageGpuMat.h"
#include "WatchedImageHelpers.h"

using namespace Microsoft::ImageWatch;
using namespace Microsoft::Research::NativeImage;
using namespace System::Collections::Generic;

namespace
{
	bool GetChildValue(cli::array<Tuple<String^, String^>^>^ children,
		String^ name, String^% value)
	{
		String^ error = nullptr;
		return WatchedImageHelpers::GetPropertyChildValue(
			children, name, value, error);
	}
}

void Microsoft::ImageWatch::WatchedImageGpuMat::DoReloadInfo(
	WatchedImageInfo^% info)
{
	info = nullptr;

	auto gpuMatExpr = String::Format("({0})0x{1:x}",
		ObjectPointerType, ObjectAddress);
	auto children = WatchedImageHelpers::GetEvaluatedExpressionChildrenInfo(
		InspectionContext, Frame, gpuMatExpr);
	if (children == nullptr)
		return;

	String^ value = nullptr;
	if (!GetChildValue(children, "[type]", value) ||
		!WatchedImageHelpers::TryParseNeutralElFormatString(
			value, elementFormat_))
	{
		return;
	}

	Int64 channels = 0;
	if (!GetChildValue(children, "[channels]", value) ||
		!WatchedImageHelpers::TryParseInt64(value, channels) ||
		channels <= 0 || channels > VT_IMG_BANDS_MAX)
	{
		return;
	}
	numBands_ = (UInt32)channels;

	if (!GetChildValue(children, "[width]", value) ||
		!WatchedImageHelpers::TryParseUInt32(value, width_) ||
		!GetChildValue(children, "[height]", value) ||
		!WatchedImageHelpers::TryParseUInt32(value, height_) ||
		!GetChildValue(children, "[data]", value) ||
		!WatchedImageHelpers::TryParseUInt64(value, gpuPixelAddress_) ||
		!GetChildValue(children, "[stride]", value) ||
		!WatchedImageHelpers::TryParseUInt32(value, gpuStride_))
	{
		return;
	}

	info = gcnew WatchedImageInfo();
	info->IsInitialized = true;
	info->Width = width_;
	info->Height = height_;
	info->NumBytesPerPixel =
		VT_IMG_ELSIZE(elementFormat_) * numBands_;
	info->ViewerPixelFormat =
		VT_IMG_MAKE_TYPE(elementFormat_, numBands_);
	info->HasNativePixelValues = true;
	info->HasNativePixelAddress = false;
	info->PixelAddress = 0;
	info->NumStrideBytes = 0;
}

void Microsoft::ImageWatch::WatchedImageGpuMat::DoReloadPixels(
	bool% hasPixelsLoaded)
{
	hasPixelsLoaded = false;

	if (!HasValidInfo())
		return;
	if (GpuInspectionContext == nullptr)
	{
		LogError("ERROR: GPU function-evaluation context is unavailable");
		return;
	}

	String^ value = nullptr;
	String^ type = nullptr;
	UInt64 hostPixelAddress = 0;
	const UInt64 rowBytes = (UInt64)width_ *
		(VT_IMG_ELSIZE(elementFormat_) * numBands_);
	const UInt64 numBytes = rowBytes * height_;
	if (rowBytes == 0 || numBytes > Int32::MaxValue ||
		gpuPixelAddress_ == 0 || gpuStride_ < rowBytes)
	{
		LogError("ERROR: invalid GpuMat geometry for host download");
		return;
	}

	try
	{
		hostPixelAddress = Process->AllocateVirtualMemory(
			0, (Int32)numBytes, 0x3000, 0x04);
	}
	catch (...)
	{
		LogError(String::Format(
			"ERROR: cannot allocate {0}-byte host buffer for GPU download",
			numBytes));
		return;
	}

	try
	{
		auto downloadExpr = String::Format(
			"((int(*)(void*,size_t,const void*,size_t,size_t,size_t,int))"
			"cudaMemcpy2D)((void*)0x{0:x}, (size_t){1}, "
			"(const void*)0x{2:x}, (size_t){3}, (size_t){1}, "
			"(size_t){4}, 2)",
			hostPixelAddress, rowBytes, gpuPixelAddress_, gpuStride_,
			height_);
		Int32 cudaResult = 0;
		if (!WatchedImageHelpers::EvaluateExpression(
			GpuInspectionContext, Frame, downloadExpr, value, type) ||
			!WatchedImageHelpers::TryParseInt32(value, cudaResult) ||
			cudaResult != 0)
		{
			LogError(String::Format(
				"ERROR: cudaMemcpy2D failed ({0}): {1}",
				value == nullptr ? "evaluation error" : value, downloadExpr));
			return;
		}

		hasPixelsLoaded = WatchedImageHelpers::LoadRemoteVTCImg(
			GetReaderWriter(), hostPixelAddress, (int)rowBytes, 0, Process);
	}
	finally
	{
		try
		{
			Process->FreeVirtualMemory(hostPixelAddress, 0, 0x8000);
		}
		catch (...)
		{
			LogError(String::Format(
				"ERROR: cannot release host download buffer 0x{0:x}",
				hostPixelAddress));
		}
	}
}
