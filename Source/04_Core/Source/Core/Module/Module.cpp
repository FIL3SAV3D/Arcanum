#include "Core/Module/Module.h"

#include <cstdio>
#include <exception>
#include <stdexcept>
#include <string>
#include <system_error>

namespace arcanum
{
    namespace
    {
        SModuleAPI queryModuleAPI( const CDynamicLibrary& _library, ModuleId _expected_id )
        {
            const auto get_module_api = _library.getFunction<GetModuleAPIFunction>( kModuleEntryPoint );

            SModuleAPI api{};

            const EModuleResult result = get_module_api( kModuleABIVersion, sizeof( SModuleAPI ), &api );

            if ( result != EModuleResult::Success )
            {
                throw std::runtime_error( "Failed to retrive module API. Result: " + std::to_string( static_cast<std::uint32_t>( result ) ) );
            }

            if ( api.abi_version != kModuleABIVersion || api.struct_size != sizeof( SModuleAPI ) )
            {
                throw std::runtime_error( "Incompatible module API." );
            }

            if ( api.module_id != _expected_id )
            {
                throw std::runtime_error( "Unexpected module identity." );
            }

            if ( api.create == nullptr || api.destroy == nullptr || api.update == nullptr )
            {
                throw std::runtime_error( "Incomplete module API." );
            }

            return api;
        }

        std::unique_ptr<void, ModuleDestroyFunction> createModuleInstance( const SModuleAPI& _api, const SHostAPI& _host, const SModuleStateView& _state )
        {
            if ( _host.abi_version != kModuleABIVersion || _host.struct_size != sizeof( SHostAPI ) || _host.log == nullptr )
            {
                throw std::invalid_argument( "Invalid host API." );
            }

            ModuleContext context = nullptr;

            const EModuleResult result = _api.create( &_host, &_state, &context );

            if ( result != EModuleResult::Success )
            {
                if ( context != nullptr )
                {
                    throw std::runtime_error( "Module violated its creation contract." );
                }

                throw std::runtime_error( "Failed to create module instance. Result: " + std::to_string( static_cast<std::uint32_t>( result ) ) );
            }

            if ( context == nullptr )
            {
                throw std::runtime_error( "Module returned an invalid instance." );
            }

            return std::unique_ptr<void, ModuleDestroyFunction>( context, _api.destroy );
        }
    }

    CModuleArtifact::CModuleArtifact( const std::filesystem::path& _source, const std::filesystem::path& _staging_root, SModuleToken _token )
    {
        if ( _source.empty() || _staging_root.empty() )
        {
            throw std::invalid_argument( "Invalid module artifact path." );
        }

        if ( _token.module_id == kInvalidModuleId || _token.generation == 0 )
        {
            throw std::invalid_argument( "Invalid module token." );
        }

        const std::filesystem::path source       = std::filesystem::absolute( _source );
        const std::filesystem::path staging_root = std::filesystem::absolute( _staging_root );

        std::filesystem::create_directories( staging_root );

        const std::string prefix = "module-" + std::to_string( _token.module_id ) + "-" + std::to_string( _token.generation ) + "-";

        constexpr std::uint32_t kMaxAttempts = 1024;

        for ( std::uint32_t attempt = 0; attempt < kMaxAttempts; ++attempt )
        {
            const std::string name = prefix + std::to_string( attempt );

            std::filesystem::path filename = name;
            filename += source.extension();

            m_directory = staging_root / name;
            m_path      = m_directory / filename;

            if ( !std::filesystem::create_directory( m_directory ) )
            {
                continue;
            }

            try
            {
                if ( !std::filesystem::copy_file( source, m_path ) )
                {
                    throw std::runtime_error( "Failed to stage module artifact." );
                }

                return;
            }
            catch ( ... )
            {
                cleanup();

                throw;
            }
        }

        throw std::runtime_error( "Failed to allocate a unique module directory." );
    }

    CModuleArtifact::~CModuleArtifact() noexcept
    {
        cleanup();
    }

    const std::filesystem::path& CModuleArtifact::getPath() const noexcept
    {
        return m_path;
    }

    void CModuleArtifact::cleanup() noexcept
    {
        try
        {
            std::error_code error;

            std::filesystem::remove_all( m_directory, error );

            if ( error )
            {
                std::fprintf( stderr, "[Core] Failed to remove staged module '%s'. Error: %d\n", m_directory.filename().string().c_str(), error.value() );
            }
        }
        catch ( const std::exception& _error )
        {
            std::fprintf( stderr, "[Core] Artifact cleanup failed: %s\n", _error.what() );
        }
        catch ( ... )
        {
            std::fputs( "[Core] Unexpected artifact cleanup failure.\n", stderr );
        }
    }

    CModule::CModule(
        const std::filesystem::path& _source,
        const std::filesystem::path& _staging_root,
        SModuleToken                 _token,
        const SHostAPI&              _host,
        const SModuleStateView&      _state
    )
        : m_token( _token ), m_artifact( _source, _staging_root, _token ), m_library( m_artifact.getPath() ),
          m_api( queryModuleAPI( m_library, _token.module_id ) ), m_instance( createModuleInstance( m_api, _host, _state ) )
    {
    }

    EModuleResult CModule::update() noexcept
    {
        return m_api.update( m_instance.get() );
    }

    SModuleToken CModule::getToken() const noexcept
    {
        return m_token;
    }

    ModuleVersion CModule::getVersion() const noexcept
    {
        return m_api.module_version;
    }

    const std::filesystem::path& CModule::getArtifactPath() const noexcept
    {
        return m_artifact.getPath();
    }
}
