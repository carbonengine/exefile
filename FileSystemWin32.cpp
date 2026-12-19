// Copyright © 2021 CCP ehf.
#include "StdAfx.h"
#if _WIN32

#include "FileSystem.h"
#include <shlobj.h> //for SHGetFolderPath

std::wstring GetAppdataFolder()
{
	wchar_t path[MAX_PATH];
	return SUCCEEDED( SHGetFolderPathW( nullptr, CSIDL_LOCAL_APPDATA, nullptr, SHGFP_TYPE_CURRENT, path ) ) ? path : L"";
}

bool CreateDirectoryRec(const wchar_t* dir)
{
	BOOL created = CreateDirectoryW( dir, nullptr );
	if( !created && GetLastError() == ERROR_PATH_NOT_FOUND )
	{
		std::wstring full( dir );
		auto separator = full.find_last_of( L"/\\" );
		if( separator == std::wstring::npos || !CreateDirectoryRec( full.substr( 0, separator ).c_str() ) )
			return false;
		created = CreateDirectoryW( dir, nullptr );
	}

	if( created )
		return true;
	if( GetLastError() != ERROR_ALREADY_EXISTS )
		return false;

	DWORD attributes = GetFileAttributesW( dir );
	return attributes != INVALID_FILE_ATTRIBUTES && ( attributes & FILE_ATTRIBUTE_DIRECTORY ) != 0;
}

const std::wstring& GetLogsFolder()
{
    static std::wstring result;
    if( !result.size() )
    {
        wchar_t path[MAX_PATH];
        HRESULT hr = SHGetFolderPathW(NULL, CSIDL_LOCAL_APPDATA, NULL, SHGFP_TYPE_CURRENT, path);
        if( SUCCEEDED(hr) )
        {
            result = std::wstring(path) + L"\\CCP\\EVE\\";
            CreateDirectoryRec(result.c_str());
        }
    }
    return result;
}
#endif
