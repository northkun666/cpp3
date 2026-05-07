#ifndef __FILE_UTILS_H__
#define __FILE_UTILS_H__
#include "IFile.h"
#include "stdio.h"
namespace gcore
{
	class CReadFile : public IReadFile
	{
	public:
		CReadFile(const string &fn, FILE *file)
		{
			FileName = fn;
			File = file;
			NotEOF = true;
		}
		~CReadFile()
		{
			fclose(File);
		}

		virtual const string &GetFileName()
		{
			return FileName;
		}

		virtual bool Eof()
		{
			return !NotEOF;
		}
		virtual void Read(void *pBuffer, u32 bufferSize, u32 *pReadSize)
		{
			size_t dwSize;
			NotEOF = fread(pBuffer, 1, bufferSize, File);
			NotEOF = dwSize > 0;

			if (pReadSize)
				*pReadSize = dwSize;
		}

	private:
		string FileName;
		FILE *File;
		bool NotEOF;
	};

	//-----------------------------------------------------
	class CWriteFile : public IWriteFile
	{
	public:
		CWriteFile(const string &fn, FILE *file)
		{
			FileName = fn;
			File = file;
		}
		~CWriteFile()
		{
			fclose(File);
		}

		virtual const string &GetFileName()
		{
			return FileName;
		}

		virtual void Write(void *pBuffer, u32 bufferSize)
		{
			int rs = fwrite(pBuffer, bufferSize, 1, File);
		}

	private:
		string FileName;
		FILE *File;
	};

	//---------------------------------------------------------------
	class GMemoReadFile : public IReadFile
	{
	public:
		GMemoReadFile(void *buffer, u32 size, const string &name)
			: Name(name)
		{
			Buffer = (u8 *)buffer;
			Pointer = Buffer;
			BufferSize = size;
		}

		~GMemoReadFile()
		{
		}

		const string &GetFileName()
		{
			return Name;
		}

		bool Eof()
		{
			return (Pointer >= Buffer);
		}

		void Read(void *pBuffer, u32 bufferSize, u32 *pReadSize)
		{
			u32 readSize = 0;
			u8 *pBuffer2 = (u8 *)pBuffer;
			while (Pointer < (Buffer + BufferSize) && readSize < bufferSize)
			{
				*pBuffer2 = *Pointer;
				pBuffer2++;
				Pointer++;
				readSize++;
			}
			if (pReadSize)
				*pReadSize = readSize;
		}

		static GMemoReadFile *Create(const void *buffer, u32 size, const string &name="")
		{
			return new GMemoReadFile((u8 *)buffer, size, name);
		}

	public:
		u8 *Buffer;
		u32 BufferSize;
		u8 *Pointer;
		string Name;
	};
	//----------------------------------------------------------------------

	class GMemoWriteFile : public IWriteFile
	{
		const int STACK_SIZE = 1024;

	public:
		GMemoWriteFile(const string &name)
		{
			Buffer = (u8 *)malloc(STACK_SIZE);
			Name = name;
			BufferSize = STACK_SIZE;
			DataSize = 0;
			memset(Buffer, 0, BufferSize);
		}

		~GMemoWriteFile()
		{
			free(Buffer);
		}
		//!
		const string &GetFileName()
		{
			return Name;
		}
		void Write(void *pBuffer, u32 bufferSize)
		{
			if (DataSize + bufferSize > BufferSize)
			{
				u32 newSize = BufferSize + STACK_SIZE;
				u8 *newBuffer = (u8 *)malloc(newSize);
				memset(newBuffer, 0, newSize);
				memcpy(newBuffer, Buffer, BufferSize);

				BufferSize = newSize;
				free(Buffer);
				Buffer = newBuffer;
			}

			int i = 0;
			u8 *pointer = (u8 *)pBuffer;
			while (i < bufferSize)
			{
				Buffer[DataSize] = pointer[i];
				DataSize++;
				i++;
			}
		}

		u8 *GetBuffer()
		{
			return Buffer;
		}

		u32 GetDataSize()
		{
			return DataSize;
		}

		void Reset()
		{
			DataSize = 0;
		}

		static GMemoWriteFile *Create(const string &name="")
		{
			return new GMemoWriteFile(name);
		}

	public:
		u8 *Buffer;
		u32 BufferSize;
		u32 DataSize;
		string Name;
	};

	inline bool GetKV(const string &line, string &k, string &v)
	{
		int pos = line.find_first_of('=');

		if (pos != -1)
		{
			k = line;
			k = k.substr(0, pos);
			v = line;
			v = v.substr(pos + 1, line.size() - pos - 1);
			return true;
		}
		return false;
	}

	class FileUtils
	{
	public:
		static inline void WriteString(const string &str, IWriteFile *pStream)
		{
			u32 size = str.size();

			if (size > 1024)
				size = 1024;

			pStream->Write(&size, sizeof(size));
			pStream->Write((void *)str.c_str(), sizeof(char) * size);
		}

		static inline string ReadString(IReadFile *pStream)
		{
			static char buffer[1025];
			memset(buffer, 0, sizeof(char) * 1025);

			u32 size = 0;
			pStream->Read(&size, sizeof(size));
			pStream->Read(buffer, sizeof(char) * size);
			return string(buffer);
		}

		static inline wstring ReadLineW(IReadFile *pStream)
		{
			wchar_t c;
			wchar_t buffer[4096];
			memset(buffer, 0, 4096 * 2);
			int n = 0;

			c = '\n';
			while ((c == L'\n' || c == L'\r') && !pStream->Eof())
			{
				pStream->Read(&c, sizeof(c), 0);
			}

			if (c != L'\n' || c != L'\r')
			{
				while (c != L'\n' && c != L'\r' && !pStream->Eof())
				{
					buffer[n++] = c;
					pStream->Read(&c, sizeof(c), 0);
				}
			}
			return wstring(buffer);
		}

		static inline string ReadLine(IReadFile *pStream)
		{
			char c;
			char buffer[4096];
			memset(buffer, 0, 4096);
			int n = 0;

			c = '\n';
			while ((c == '\n' || c == '\r') && !pStream->Eof())
			{
				pStream->Read(&c, sizeof(c), 0);
			}

			if (c != '\n' || c != '\r')
			{
				while (c != '\n' && c != '\r' && !pStream->Eof())
				{
					buffer[n++] = c;
					pStream->Read(&c, sizeof(c), 0);
				}
			}
			return string(buffer);
		}

		static IReadFile *CreateReadFile(const char *fn);

		static IWriteFile *CreateWriteFile(const char *fn);
	};
}
#endif