// Guids.cs
// MUST match guids.h
using System;

namespace Microsoft.ImageWatch
{
    static class GuidList
    {
        public const string guidImageWatchPkgString = "86da6c32-c899-4ad6-919c-a2f8fb680112";
        public const string guidImageWatchCmdSetString = "c24e7e66-b3d7-4348-98fe-40d9c23c1526";
        public const string guidToolWindowPersistanceString = "86331c73-9cc0-41ce-be15-f64965830ad7";

        public static readonly Guid guidImageWatchCmdSet = new Guid(guidImageWatchCmdSetString);
    };
}