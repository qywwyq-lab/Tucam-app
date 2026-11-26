#ifndef _MULTIFILE_API_H_
#define _MULTIFILE_API_H_

#ifdef MULTIFILE_LIB_EXPORTS
#define CMULTIFILE_LIB_API extern "C" __declspec(dllexport)
#else
#define CMULTIFILE_LIB_API extern "C" __declspec(dllimport)
#endif

CMULTIFILE_LIB_API	bool Init_MultiFile(
	char                *pstrPath,      /*	[in] the IMG Path .tiff or .raw	 */
	int					width,			/*	[in] the IMG Width			*/
	int					height,			/*	[in] the IMG Height			*/
	int					channels,		/*	[in] the IMG Channel 1\3	*/
	int					depth,			/*	[in] the IMG Depth Data 8\16	*/
	int                 stackNumber,    /*  [in] the IMG StackNumber    */
	int                 blocks = 1,
	int                 index = 0
	);      /* Create IMG File */

CMULTIFILE_LIB_API	bool Open_MultiFile(char *pstrPath = nullptr, int index = 0);  /*	Open File	*/

CMULTIFILE_LIB_API	bool Append_FileBuffer(
	const unsigned char	*pBuffer,	    /*	[in] the IMG Buffer		*/
	int                 bufferSize,     /*  [in] the IMG Data Size  */
	int                 index = 0       /*  [in] the IMG Data Index */
	);

CMULTIFILE_LIB_API	bool Close_MultiFile(int index = 0);                           /*	Close File	*/

CMULTIFILE_LIB_API	bool Uninit_MultiFile(int index = 0);                           /*	Uninit File	*/

#endif