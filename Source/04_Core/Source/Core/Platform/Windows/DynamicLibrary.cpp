#include "Core/Platform/DynamicLibrary.h"

#include <cstdio>
#include <exception>
#include <stdexcept>
#include <string>
#include <system_error>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <Windows.h>

namespace arcanum
{
    CDynamicLibrary::CDynamicLibrary( const std::filesystem::path& _path )
    {
        if ( _path.empty() )
        {
            throw std::invalid_argument( "Dynamic library path is empty." );
        }

        const std::filesystem::path absolute_path = std::filesystem::absolute( _path );

        m_handle = ::LoadLibraryExW( absolute_path.c_str(), nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS );

        if ( m_handle == nullptr )
        {
            const DWORD error = ::GetLastError();

            throw std::system_error( static_cast<int>( error ), std::system_category(), "Failed to load dynamic library" );
        }
    }

    CDynamicLibrary::~CDynamicLibrary() noexcept
    {
        if ( m_handle == nullptr )
        {
            return;
        }

        if ( !::FreeLibrary( static_cast<HMODULE>( m_handle ) ) )
        {
            const DWORD error = ::GetLastError();

            std::fprintf( stderr, "Failed to release dynamic library. Error %lu\n", error );

            std::terminate();
        }
    }

    CDynamicLibrary::Symbol CDynamicLibrary::getSymbol( const char* _name ) const
    {
        if ( _name == nullptr || _name[0] == '\0' )
        {
            throw std::invalid_argument( "Dynamic library symbol name is empty." );
        }

        const FARPROC symbol = ::GetProcAddress( static_cast<HMODULE>( m_handle ), _name );

        if ( symbol == nullptr )
        {
            const DWORD error = ::GetLastError();

            throw std::system_error( static_cast<int>( error ), std::system_category(), std::string( "Failed to resolve dynamic library symbol: " ) + _name );
        }

        return std::bit_cast<Symbol>( symbol );
    }
}
