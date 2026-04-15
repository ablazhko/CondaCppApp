#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include <chrono>
#include <iomanip>
#include <ctime>
#include <zip.h>

#ifdef _WIN32
#include <windows.h>
#include <Lmcons.h>
#elif defined(__linux__)
#include <sys/utsname.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/sysinfo.h>
#else
#include <sys/utsname.h>
#include <unistd.h>
#include <sys/types.h>
#endif

static std::string getOsName()
{
#ifdef _WIN32
    return "Windows";
#elif defined(__APPLE__)
    return "macOS";
#elif defined(__linux__)
    return "Linux";
#elif defined(__unix__)
    return "Unix";
#else
    return "Unknown OS";
#endif
}

static std::string getArchitecture()
{
#if defined(_M_X64) || defined(__x86_64__) || defined(__amd64__)
    return "x86_64";
#elif defined(_M_IX86) || defined(__i386__)
    return "x86";
#elif defined(_M_ARM64) || defined(__aarch64__)
    return "ARM64";
#elif defined(_M_ARM) || defined(__arm__)
    return "ARM";
#else
    return "Unknown architecture";
#endif
}

static std::string getHostName()
{
    char buffer[256] = {0};
#ifdef _WIN32
    DWORD length = ARRAYSIZE(buffer);
    if (GetComputerNameA(buffer, &length) != 0)
    {
        return std::string(buffer);
    }
#else
    if (gethostname(buffer, sizeof(buffer)) == 0)
    {
        return std::string(buffer);
    }
#endif
    return "Unknown host";
}

static uint64_t getPhysicalMemoryMB()
{
#ifdef _WIN32
    MEMORYSTATUSEX status;
    status.dwLength = sizeof(status);
    if (GlobalMemoryStatusEx(&status))
    {
        return static_cast<uint64_t>(status.ullTotalPhys / (1024 * 1024));
    }
#elif defined(__linux__)
    struct sysinfo info;
    if (sysinfo(&info) == 0)
    {
        return static_cast<uint64_t>((info.totalram * info.mem_unit) / (1024ULL * 1024ULL));
    }
#else
    // macOS or other Unix-like systems: fall back to 0 if unavailable
#endif
    return 0;
}

static std::string getCurrentTimeString()
{
    auto now = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    std::tm localTime;
#ifdef _WIN32
    localtime_s(&localTime, &currentTime);
#else
    localtime_r(&currentTime, &localTime);
#endif
    std::ostringstream oss;
    oss << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

int main()
{
    std::cout << "=== Simple System Info ===\n";
    std::cout << "Timestamp:            " << getCurrentTimeString() << "\n";
    std::cout << "Host name:            " << getHostName() << "\n";
    std::cout << "Operating system:     " << getOsName() << "\n";
    std::cout << "Architecture:         " << getArchitecture() << "\n";
    std::cout << "C++ standard:        " << __cplusplus << "\n";
    std::cout << "Hardware threads:     " << std::thread::hardware_concurrency() << "\n";

    uint64_t totalMemoryMB = getPhysicalMemoryMB();
    if (totalMemoryMB > 0)
    {
        std::cout << "Installed RAM (MB):   " << totalMemoryMB << "\n";
    }
    else
    {
        std::cout << "Installed RAM (MB):   " << "Unavailable" << "\n";
    }

#ifdef _WIN32
    OSVERSIONINFOEXA versionInfo = {0};
    versionInfo.dwOSVersionInfoSize = sizeof(versionInfo);
    if (GetVersionExA(reinterpret_cast<OSVERSIONINFOA*>(&versionInfo)))
    {
        std::cout << "OS version:           " << versionInfo.dwMajorVersion << "." << versionInfo.dwMinorVersion << " (build " << versionInfo.dwBuildNumber << ")\n";
    }
    else
    {
        std::cout << "OS version:           " << "Unavailable" << "\n";
    }
#else
    struct utsname unameData;
    if (uname(&unameData) == 0)
    {
        std::cout << "OS release:           " << unameData.release << "\n";
        std::cout << "OS machine:           " << unameData.machine << "\n";
    }
    else
    {
        std::cout << "OS release:           " << "Unavailable" << "\n";
    }
#endif

    std::cout << "==========================\n";
    std::cout << "Using libzip version: " << zip_libzip_version() << std::endl;
    std::cout << "==========================\n";
    return 0;
}
