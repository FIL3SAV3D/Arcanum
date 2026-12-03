project "Core"
    kind "StaticLib"
    language "C++"
    cppdialect "C++20"

    files
    {
        "Source/**.h",
        "Source/**.cpp",
    }

    includedirs
    {
        "Source",
    }

    filter "system:windows"
        systemversion "latest"

        files
        {
            "Source/Core/Platform/Windows/**.cpp",
        }
    
    filter {}