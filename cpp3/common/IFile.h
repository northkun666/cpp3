#ifndef __I_FILE_H__
#define __I_FILE_H__

#include "GUnknown.h"
#include <vector>
#include <string>
#include <stdlib.h>
#include <memory.h>
using namespace std;

namespace gcore
{
	class IReadFile: public GUnknown
	{
	public:
		
		virtual const string& GetFileName()=0;
 
		virtual bool Eof()=0;
 
		virtual void Read(void* pBuffer,u32 bufferSize,u32* pReadSize=NULL)=0;

		template<class T>
		void Read(T& val)
		{
			Read(&val,sizeof(T));
		}
	};
 
	class   IWriteFile:public GUnknown
	{
	public:
		virtual const string& GetFileName()=0;
		 
		virtual void Write(void* pBuffer,u32 bufferSize)=0;	

		template<class T>
		void Write(T& val)
		{
			Write(&val,sizeof(T));
		}
	};
}

#endif