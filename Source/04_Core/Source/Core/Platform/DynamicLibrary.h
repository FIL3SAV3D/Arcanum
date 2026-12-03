#pragma once

#include <bit>
#include <filesystem>
#include <type_traits>

namespace arcanum
{
    class CDynamicLibrary final
    {
    public:
        explicit CDynamicLibrary( const std::filesystem::path& _path );
        ~CDynamicLibrary() noexcept;

        CDynamicLibrary( const CDynamicLibrary& )            = delete;
        CDynamicLibrary& operator=( const CDynamicLibrary& ) = delete;

        CDynamicLibrary( CDynamicLibrary&& )            = delete;
        CDynamicLibrary& operator=( CDynamicLibrary&& ) = delete;

        template <typename Function> [[nodiscard]] Function getFunction( const char* _name ) const
        {
            static_assert( std::is_pointer_v<Function> );
            static_assert( std::is_function_v<std::remove_pointer_t<Function>> );

            return std::bit_cast<Function>( getSymbol( _name ) );
        }

    private:
        using Symbol = void ( * )();

        [[nodiscard]] Symbol getSymbol( const char* _name ) const;

        void* m_handle = nullptr;
    };
}
