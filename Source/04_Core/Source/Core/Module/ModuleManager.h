#pragma once

#include "Core/Module/Module.h"

#include <filesystem>
#include <memory>
#include <unordered_map>

namespace arcanum
{
    class CModuleManager final
    {
    public:
        CModuleManager( const std::filesystem::path& _staging_root, const SHostAPI& _host );
        ~CModuleManager() noexcept = default;

        CModuleManager( const CModuleManager& )            = delete;
        CModuleManager& operator=( const CModuleManager& ) = delete;

        CModuleManager( CModuleManager&& )            = delete;
        CModuleManager& operator=( CModuleManager&& ) = delete;

        [[nodiscard]] SModuleToken load( const std::filesystem::path& _source, ModuleId _module_id, const SModuleStateView& _state );

        [[nodiscard]] SModuleToken reload( SModuleToken _token, const std::filesystem::path& _source );

        [[nodiscard]] bool unload( SModuleToken _token );
        [[nodiscard]] bool isLoaded( SModuleToken _token ) const;

        [[nodiscard]] EModuleResult update( SModuleToken _token );

    private:
        struct SLoadedModule
        {
            SModuleStateView         state;
            std::unique_ptr<CModule> module;
        };

        [[nodiscard]] SModuleToken   allocateToken( ModuleId _module_id );
        [[nodiscard]] SLoadedModule& getActiveModule( SModuleToken _token );

        std::filesystem::path m_staging_root;
        SHostAPI              m_host;
        ModuleGeneration      m_next_generation = 1;

        std::unordered_map<ModuleId, SLoadedModule> m_modules;
    };
}
