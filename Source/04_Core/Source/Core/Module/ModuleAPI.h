#pragma once

#include "Core/Module/HostAPI.h"

namespace arcanum
{
    using ModuleCreateFunction =
        EModuleResult( ARCANUM_MODULE_CALL* )( const SHostAPI* _host, const SModuleStateView* _state, ModuleContext* _context ) noexcept;

    using ModuleDestroyFunction = void( ARCANUM_MODULE_CALL* )( ModuleContext _context ) noexcept;

    using ModuleUpdateFunction = EModuleResult( ARCANUM_MODULE_CALL* )( ModuleContext _context ) noexcept;

    struct SModuleAPI
    {
        std::uint32_t abi_version;
        std::uint32_t struct_size;

        ModuleId      module_id;
        ModuleVersion module_version;

        ModuleCreateFunction  create;
        ModuleDestroyFunction destroy;
        ModuleUpdateFunction  update;
    };

    using GetModuleAPIFunction =
        EModuleResult( ARCANUM_MODULE_CALL* )( std::uint32_t _requested_abi_version, std::uint32_t _api_size, SModuleAPI* _api ) noexcept;

    inline constexpr char kModuleEntryPoint[] = "getModuleAPI";
}
