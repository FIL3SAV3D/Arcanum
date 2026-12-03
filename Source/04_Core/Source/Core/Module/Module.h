#pragma once

#include "Core/Module/ModuleAPI.h"
#include "Core/Platform/DynamicLibrary.h"

#include <filesystem>
#include <memory>

namespace arcanum
{
    class CModuleArtifact final
    {
    public:
        CModuleArtifact( const std::filesystem::path& _source, const std::filesystem::path& _staging_root, SModuleToken _token );
        ~CModuleArtifact() noexcept;

        CModuleArtifact( const CModuleArtifact& )            = delete;
        CModuleArtifact& operator=( const CModuleArtifact& ) = delete;

        CModuleArtifact( CModuleArtifact&& )            = delete;
        CModuleArtifact& operator=( CModuleArtifact&& ) = delete;

        [[nodiscard]] const std::filesystem::path& getPath() const noexcept;

    private:
        void cleanup() noexcept;

        std::filesystem::path m_directory;
        std::filesystem::path m_path;
    };

    class CModule final
    {
    public:
        CModule(
            const std::filesystem::path& _source,
            const std::filesystem::path& _staging_root,
            SModuleToken                 _token,
            const SHostAPI&              _host,
            const SModuleStateView&      _state
        );
        ~CModule() noexcept = default;

        CModule( const CModule& )            = delete;
        CModule& operator=( const CModule& ) = delete;

        CModule( CModule&& )            = delete;
        CModule& operator=( CModule&& ) = delete;

        [[nodiscard]] EModuleResult update() noexcept;

        [[nodiscard]] SModuleToken  getToken() const noexcept;
        [[nodiscard]] ModuleVersion getVersion() const noexcept;

        [[nodiscard]] const std::filesystem::path& getArtifactPath() const noexcept;

    private:
        SModuleToken    m_token;
        CModuleArtifact m_artifact;
        CDynamicLibrary m_library;
        SModuleAPI      m_api;

        std::unique_ptr<void, ModuleDestroyFunction> m_instance;
    };
}
