#ifndef VULKAN_COMMON_H
#define VULKAN_COMMON_H




#ifdef _WIN32

#define VK_USE_PLATFORM_WIN32_KHR
#define LIBRARY_TYPE HMODULE
#define GET_PROC_ADDRESS GetProcAddress
#define VK_KHR_OS_EXTENSION_NAME VK_KHR_WIN32_SURFACE_EXTENSION_NAME

#define VK_SURFACE_CREATE_INFO_KHR VkWin32SurfaceCreateInfoKHR
#define VK_CREATE_SURFACE_KHR vkCreateWin32SurfaceKHR

#endif // !_WIN32




#define ENABLE_VALIDATION_LAYER
#define VK_NO_PROTOTYPES
#define APPLICATION_NAME "application name"
#define ENGINE_NAME "engine name"
#define VK_VERSION VK_API_VERSION_1_4




#include"vulkan/vulkan.h"




namespace vk
{
	inline VkInstance		instance;
	inline VkSurfaceKHR		surface;
	inline VkDevice			device;
	inline VkPhysicalDevice physical_device;
	inline VkSwapchainKHR	swapchain;
}




#include<iostream>
#include<vector>
#include<fstream>
#include"vulkan objects.h"
#include"win32.h"




#endif // !VULKAN_COMMON_H