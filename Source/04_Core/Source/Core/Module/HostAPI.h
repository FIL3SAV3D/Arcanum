#pragma once

#include "ModuleTypes.h"

namespace arcanum
{
    using HostLogFunction = void( ARCANUM_MODULE_CALL* )( void* _context, const char* _message ) noexcept;

    struct SHostAPI
    {
        std::uint32_t abi_version;
        std::uint32_t struct_size;

        void*           context;
        HostLogFunction log;
    };
}
