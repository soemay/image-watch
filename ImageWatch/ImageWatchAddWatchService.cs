using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Runtime.InteropServices;

namespace Microsoft.ImageWatch
{
    [Guid("5505e8af-98bf-4e32-bf09-0c9309eb7e0c")]
    public interface IImageWatchAddWatchService 
    {
        void AddWatch(string expression);        
    }
    
    public class ImageWatchAddWatchEventArgs : EventArgs
    {
        public string Expression { get; set; }
    }
        
    public class ImageWatchAddWatchService : IImageWatchAddWatchService
    {
        public event EventHandler Add;

        private void OnAdd(string expression)
        {
            if (Add != null)
            {
                Add(this, new ImageWatchAddWatchEventArgs()
                {
                    Expression = expression
                });
            }
        }

        public void AddWatch(string expression)
        {
            Microsoft.VisualStudio.Shell.ThreadHelper.ThrowIfNotOnUIThread();

            ImageWatchForkPackage.ShowToolWindow();
            OnAdd(expression);
        }
    }
}
