#ifndef VULKAN_OBJECTS_H
#define VULKAN_OBJECTS_H

#ifdef _WIN32

#include<Windows.h>

#endif // _WIN32




bool create_shader_module (const VkDevice &, VkShaderModule &, const char*);
void destroy_shader_module(const VkDevice &, VkShaderModule &);

void destroy_instance		(VkInstance &);
void destroy_surface		(const VkInstance &, VkSurfaceKHR &);
void destroy_device			(VkDevice &);
void destroy_swapchain		(const VkDevice &, VkSwapchainKHR &);
void destroy_image_view		(const VkDevice &, VkImageView &);
void destroy_command_pool	(const VkDevice &, VkCommandPool &);
void destroy_semaphore		(const VkDevice &, VkSemaphore &);
void destroy_fence			(const VkDevice &, VkFence &);
void destroy_pipeline_layout(const VkDevice &, VkPipelineLayout &);
void destroy_pipeline		(const VkDevice &, VkPipeline &);
void destroy_buffer			(const VkDevice &, VkBuffer &);

void free_memory(const VkDevice &, VkDeviceMemory &);




class Library
{
private:
public:

#ifdef _WIN32

	HMODULE library = nullptr;

	Library()
	{
		library = LoadLibrary(L"vulkan-1.dll");
		if (!library)
		{
			std::cout << "LoadLibrary failed." << std::endl;
			return;
		}
	}

	~Library()
	{
		if (library)
		{			
			FreeLibrary(library);
		}
	}

#endif // _WIN32

};




class Instance
{
private:
public:
	//VkInstance instance - global			

	~Instance()
	{
		destroy_instance(vk::instance);
	}
};




class Surface
{
private:
public:
	//VkSurfaceKHR surface - global object

	~Surface()
	{
		destroy_surface(vk::instance, vk::surface);
	}

};




class Device
{
private:
public:
	//VkDevice device - global object

	~Device()
	{
		destroy_device(vk::device);
	}
};




class Image_View
{
private:
public:
	VkImageView image_view = VK_NULL_HANDLE;

	~Image_View()
	{
		destroy_image_view(vk::device, image_view);
	}
};




class Swapchain
{
private:
public:
	//VkSwapchainKHR swapchain - global object	
	
	~Swapchain()
	{
		destroy_swapchain(vk::device, vk::swapchain);
	}
};




class Command_Pool
{
private:
public:
	VkCommandPool command_pool = VK_NULL_HANDLE;	

	~Command_Pool()
	{
		destroy_command_pool(vk::device, command_pool);
	}
};




class Semaphore
{
private:
public:
	VkSemaphore semaphore = VK_NULL_HANDLE;

	~Semaphore()
	{
		destroy_semaphore(vk::device, semaphore);
	}
};




class Fence
{
private:
public:
	VkFence fence = VK_NULL_HANDLE;

	~Fence()
	{
		destroy_fence(vk::device, fence);
	}
};




class Shader
{
private:
public:
	VkShaderModule shader = VK_NULL_HANDLE;

	Shader(const char* file_name)
	{
		create_shader_module(vk::device, shader, file_name);
	}

	~Shader()
	{
		destroy_shader_module(vk::device, shader);
	}

	operator bool()
	{
		if (shader == VK_NULL_HANDLE)
		{
			return false;
		}
		else
		{
			return true;
		}
	}
};




class Pipeline_Layout
{
private:
public:
	VkPipelineLayout pipeline_layout = VK_NULL_HANDLE;

	~Pipeline_Layout()
	{
		destroy_pipeline_layout(vk::device, pipeline_layout);
	}
};




class Pipeline
{
private:
public:
	VkPipeline pipeline = VK_NULL_HANDLE;

	~Pipeline()
	{
		destroy_pipeline(vk::device, pipeline);
	}
};




class Buffer
{
private:
public:
	VkBuffer buffer = VK_NULL_HANDLE;

	~Buffer()
	{
		destroy_buffer(vk::device, buffer);
	}
};




class Device_Memory
{
private:
public:
	VkDeviceMemory device_memory = VK_NULL_HANDLE;

	~Device_Memory()
	{
		free_memory(vk::device, device_memory);
	}
};

#endif // !VULKAN_OBJECTS_H