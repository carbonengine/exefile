#include "FileSystem.h"

#include <errno.h>
#include <sys/stat.h>

bool CreateDirectoryRec( const wchar_t* dir )
{
	int result = mkdir( CW2A( dir ), ACCESSPERMS );
	if( result != 0 && errno == ENOENT )
	{
		std::wstring full( dir );
		auto separator = full.find_last_of( L"/\\" );
		if( separator == std::wstring::npos || !CreateDirectoryRec( full.substr( 0, separator ).c_str() ) )
			return false;
		result = mkdir( CW2A( dir ), ACCESSPERMS );
	}

	if( result == 0 )
		return true;
	if( errno != EEXIST )
		return false;

	struct stat info;
	return stat( CW2A( dir ), &info ) == 0 && S_ISDIR( info.st_mode );
}
const std::wstring& GetLogsFolder()
{
	static std::wstring result;
	if( result.empty() )
	{
		std::wstring appDataFolder = (const wchar_t*)CA2W( GetAppdataFolder().c_str() );
		if( !appDataFolder.empty() )
		{
			result = appDataFolder + L"/CCP/EVE";
		}
	}
	return result;
}
