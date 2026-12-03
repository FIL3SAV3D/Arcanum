#include "Core/Module/ModuleManager.h"

#include <limits>
#include <stdexcept>
#include <utility>

namespace arcanum
{
    CModuleManager::CModuleManager( const std::filesystem::path& _staging_root, const SHostAPI& _host ) : m_staging_root( _staging_root ), m_host( _host )
    {
        if ( m_staging_root.empty() )
        {
            throw std::invalid_argument( "Invalid module staging directory." );
        }

        m_staging_root = std::filesystem::absolute( m_staging_root );

        if ( m_host.abi_version != kModuleABIVersion || m_host.struct_size != sizeof( SHostAPI ) || m_host.log == nullptr )
        {
            throw std::invalid_argument( "Invalid host API." );
        }
    }

    SModuleToken CModuleManager::load( const std::filesystem::path& _source, ModuleId _module_id, const SModuleStateView& _state )
    {
        if ( _module_id == kInvalidModuleId )
        {
            throw std::invalid_argument( "Invalid module identity." );
        }

        if ( m_modules.contains( _module_id ) )
        {
            throw std::logic_error( "Module is already loaded." );
        }

        const SModuleToken token = allocateToken( _module_id );

        auto module = std::make_unique<CModule>( _source, m_staging_root, token, m_host, _state );

        m_modules.emplace( _module_id, SLoadedModule{ .state = _state, .module = std::move( module ) } );

        return token;
    }

    SModuleToken CModuleManager::reload( SModuleToken _token, const std::filesystem::path& _source )
    {
        SLoadedModule& active = getActiveModule( _token );

        const SModuleToken replacement = allocateToken( _token.module_id );

        auto candidate = std::make_unique<CModule>( _source, m_staging_root, replacement, m_host, active.state );

        active.module.swap( candidate );

        candidate.reset();

        return replacement;
    }

    bool CModuleManager::unload( SModuleToken _token )
    {
        const auto iterator = m_modules.find( _token.module_id );

        if ( iterator == m_modules.end() || iterator->second.module->getToken() != _token )
        {
            return false;
        }

        m_modules.erase( iterator );

        return true;
    }

    bool CModuleManager::isLoaded( SModuleToken _token ) const
    {
        const auto iterator = m_modules.find( _token.module_id );

        return iterator != m_modules.end() && iterator->second.module->getToken() == _token;
    }

    EModuleResult CModuleManager::update( SModuleToken _token )
    {
        return getActiveModule( _token ).module->update();
    }

    SModuleToken CModuleManager::allocateToken( ModuleId _module_id )
    {
        if ( m_next_generation == std::numeric_limits<ModuleGeneration>::max() )
        {
            throw std::overflow_error( "Module generation limit reached." );
        }

        return SModuleToken{ .module_id = _module_id, .generation = m_next_generation++ };
    }

    CModuleManager::SLoadedModule& CModuleManager::getActiveModule( SModuleToken _token )
    {
        const auto iterator = m_modules.find( _token.module_id );

        if ( iterator == m_modules.end() || iterator->second.module->getToken() != _token )
        {
            throw std::invalid_argument( "Invalid or stale module token." );
        }

        return iterator->second;
    }
}
