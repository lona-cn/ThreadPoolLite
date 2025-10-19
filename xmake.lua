-- ThreadPoolLite xmake 配置文件
-- 支持 macOS、Linux 和 Windows

-- 设置项目信息
set_project("ThreadPoolLite")
set_version("1.0.0")

-- 设置C++标准
set_languages("cxx23")

-- 定义仅头文件库目标
add_rules("mode.debug", "mode.release")

-- 创建库目标 (仅头文件库)
target("ThreadPoolLite")
    set_kind("headeronly")
    add_headerfiles("ThreadPool.hpp")
    
    -- 设置安装选项
    set_installdir("include/ThreadPoolLite")
    set_installdir("$(prefix)/$(installdir)")

-- 可选的示例程序
target("example")
    set_kind("binary")
    add_files("example.cpp")
    add_deps("ThreadPoolLite")
    
    -- 添加编译选项
    if is_plat("macosx") then
        add_cxxflags("-mmacosx-version-min=13.0")
    end
    
    -- 默认为可选构建
    set_default(false)

-- 安装配置
on_install(function (target)
    if target:kind() == "headeronly" then
        -- 安装头文件
        os.cp("ThreadPool.hpp", path.join(target:installdir(), "ThreadPool.hpp"))
        
        -- 安装README文件
        os.cp("README.md", path.join(target:installdir(), "..", "README.md"))
        os.cp("README-zh.md", path.join(target:installdir(), "..", "README-zh.md"))
        os.cp("README-ar.md", path.join(target:installdir(), "..", "README-ar.md"))
    end
end)

-- 包配置
set_configvar("version", get_version())
set_configvar("description", "A modern C++23 Thread Pool implementation")
set_configvar("homepage", "https://github.com/progschj/ThreadPool")
set_configvar("license", "MIT")

-- 显示构建信息
target_end()

-- 输出使用说明
print("\nThreadPoolLite xmake 构建系统")
print("================================")
print("使用方法:")
print("  xmake           # 配置项目")
print("  xmake build     # 构建项目")
print("  xmake build example # 构建示例程序")
print("  xmake install   # 安装库 (默认路径)")
print("  xmake install -o /custom/path # 安装到自定义路径")
print("  xmake run example # 运行示例程序")
print("  xmake clean     # 清理构建文件")
print("")