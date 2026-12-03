#pragma once

#include <cstdint>

#if defined( _WIN32 )
#define ARCANUM_MODULE_CALL __cdecl
#else
#define ARCANUM_MODULE_CALL
#endif

namespace arcanum
{
    using ModuleId            = std::uint64_t;
    using ModuleVersion       = std::uint32_t;
    using ModuleGeneration    = std::uint64_t;
    using ModuleContext       = void*;
    using ModuleStateSchemaId = std::uint64_t;

    inline constexpr std::uint32_t kModuleABIVersion = 2;
    inline ModuleId                kInvalidModuleId  = 0;

    enum class EModuleResult : std::uint32_t
    {
        Success           = 0,
        InvalidArgument   = 1,
        IncompatibleABI   = 2,
        OutOfMemory       = 3,
        InternalError     = 4,
        IncompatibleState = 5
    };

    struct SModuleToken
    {
        ModuleId         module_id  = kInvalidModuleId;
        ModuleGeneration generation = 0;

        [[nodiscard]] bool operator==( const SModuleToken& ) const noexcept = default;
    };

    struct SModuleStateView
    {
        ModuleStateSchemaId schema_id      = 0;
        std::uint32_t       schema_version = 0;
        std::uint32_t       byte_size      = 0;
        void*               data           = nullptr;
    };
}
