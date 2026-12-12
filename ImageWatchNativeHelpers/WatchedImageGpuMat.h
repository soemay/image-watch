#pragma once

#include "WatchedImageImage.h"

using namespace System;

namespace Microsoft
{
	namespace ImageWatch
	{
		public ref class WatchedImageGpuMat : WatchedImageImage
		{
		public:
			void SetErrorLogAction(Action<String^>^ errorLogAction)
			{
				errorLogAction_ = errorLogAction;
			}

		protected:
			virtual void DoReloadInfo(WatchedImageInfo^% info) override;
			virtual void DoReloadPixels(bool% hasPixelsLoaded) override;

		private:
			Action<String^>^ errorLogAction_;
			int elementFormat_;
			UInt32 numBands_;
			UInt32 width_;
			UInt32 height_;
			UInt64 gpuPixelAddress_;
			UInt32 gpuStride_;

			void LogError(String^ msg)
			{
				if (errorLogAction_ != nullptr)
					errorLogAction_(msg);
			}
		};
	}
}
