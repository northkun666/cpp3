#ifndef DLLUTILS_H
#define DLLUTILS_H
	#ifdef _WIN32
		#define gcore_dll_export __declspec(dlliexport)
		#define gcore_dll_import __declspec(dllimport)
	#else
		#define gcore_dll_export __attribute__((visibility("default")))
		#define gcore_dll_import __attribute__((visibility("default")))
	#endif
#endif
