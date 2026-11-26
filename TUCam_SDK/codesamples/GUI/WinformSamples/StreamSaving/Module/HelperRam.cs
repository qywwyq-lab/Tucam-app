using System;
using System.Collections.Generic;
using System.Linq;
using System.Management;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;

namespace StreamSaving.Module
{
    public class HelperRam
    {

        #region 内存
        #region 获得内存信息API
        [DllImport("kernel32.dll")]
        [return: MarshalAs(UnmanagedType.Bool)]
        private static extern bool GlobalMemoryStatusEx(ref MEMORY_INFO mi);
        //定义内存的信息结构
        [StructLayout(LayoutKind.Sequential)]
        private struct MEMORY_INFO
        {
            public uint DWLength; //当前结构体大小
            public uint DWMemoryLoad; //当前内存使用率
            public ulong ullTotalPhys; //总计物理内存大小
            public ulong ullAvailPhys; //可用物理内存大小
            public ulong ullTotalPagefile; //总计交换文件大小
            public ulong ullAvailPagefile; //总计交换文件大小
            public ulong ullTotalVirtual; //总计虚拟内存大小
            public ulong ullAvailVirtual; //可用虚拟内存大小
            public ulong ullAvailExtendedVirtual; //保留 这个值始终为0
        }
        private static MEMORY_INFO GetMemoryInfo()
        {
            MEMORY_INFO MemoryInfo = new MEMORY_INFO();
            MemoryInfo.DWLength = (uint)System.Runtime.InteropServices.Marshal.SizeOf(MemoryInfo);
            GlobalMemoryStatusEx(ref MemoryInfo);
            return MemoryInfo;
        }
        #endregion
        /// <summary>
        /// 获取系统内存
        /// </summary>
        /// <returns></returns>
        public static ulong GetSysMemory()
        {
            MEMORY_INFO MemoryInfo = GetMemoryInfo();
            return MemoryInfo.ullTotalPhys;
        }
        /// <summary>
        /// 获取剩余内存
        /// </summary>
        /// <returns></returns>
        public static ulong GetUnUsedMemory()
        {
            MEMORY_INFO MemoryInfo = GetMemoryInfo();
            return MemoryInfo.ullAvailPhys;
        }

        public static string ConvertBytes(long len)
        {
            double dlen = len;
            string[] sizes = { "B", "KB", "MB", "GB", "TB" };
            int order = 0;
            while (dlen >= 1024 && order + 1 < sizes.Length)
            {
                order++;
                dlen = dlen / 1024;
            }
            return String.Format("{0:0.##} {1}", dlen, sizes[order]);
        }
        #endregion

        public UInt64 GetTotalRamMB()
        {           
            return GetSysMemory() >> 20;
        }
        public UInt64 GetAvailRamMB()
        {            
            return GetUnUsedMemory() >> 20;
        }

        public UInt64 GetFrames(UInt64 totalBytes, UInt64 frameBytes)
        {
            ulong frameCount = (0 == frameBytes) ? 0 : totalBytes / frameBytes;

            return frameCount;
        }

        public UInt64 GetNeedRamBytes(UInt64 frameBytes, UInt64 frames)
        {
            return (frameBytes* frames);
        }

        public UInt64 GetToBeSavedFramesMax(UInt64 frameBytes, UInt64 keepRam = 0)
        {
            UInt64 totalRamMB = GetTotalRamMB();
            UInt64 availRamMB = GetAvailRamMB();

            /* We allow allocation of memory up to bigger value from these:
            - 80% of total RAM
            - whole available RAM reduced by 2048MB (former 1GB limit seemed to
            activate Windows swapping and caused huge performance glitches) */

            UInt64 dontTouchRamMB = 128;
            if (IntPtr.Size == 4)
            {
                dontTouchRamMB = 128;
            }
            else
            {
                dontTouchRamMB = Math.Min(totalRamMB * (100 - 80) / 100, 2048);
            }

            UInt64 maxFreeRamMB = (availRamMB >= dontTouchRamMB) ? availRamMB - dontTouchRamMB : 0;

            // Left shift by 20 bits "converts" megabytes to bytes
            UInt64 maxFreeRamBytes = (maxFreeRamMB << 20) - keepRam;
            UInt64 maxNewFrameCount = (0 == frameBytes) ? 0 : maxFreeRamBytes / frameBytes;

            return maxNewFrameCount;
        }
    }
}
