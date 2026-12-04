#include"vulkan functions.h"

PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr;

#define GLOBAL_COMMANDS(name) PFN_##name name;
#define INSTANCE_COMMANDS(name) PFN_##name name;
#define INSTANCE_EXTENSION_COMMANDS(name, extension) PFN_##name name;
#define DEVICE_COMMANDS(name) PFN_##name name;
#define DEVICE_EXTENSION_COMMANDS(name, extension) PFN_##name name;

#include"vulkan functions.inl"




bool global_commands(const LIBRARY_TYPE &library)
{
	if (library == nullptr)
	{
		cout << "global_commands failed - library is NULL." << endl;
		return false;
	}

	vkGetInstanceProcAddr = (PFN_vkGetInstanceProcAddr)GET_PROC_ADDRESS(library, "vkGetInstanceProcAddr");
	if (!vkGetInstanceProcAddr)
	{
		cout << "GLOBAL_COMMAND failed: vkGetInstanceProcAddr" << endl;
		return false;
	}

#define GLOBAL_COMMANDS(name)											\
	name = (PFN_##name)vkGetInstanceProcAddr(VK_NULL_HANDLE, #name);	\
	if (!name)															\
	{																	\
		cout << "GLOBAL_COMMAND failed: " << #name << endl;				\
		return false;													\
	}

#include"vulkan functions.inl"

	return true;
}




bool instance_commands(const VkInstance &instance, const vector<const char*> &extensions)
{
	if (instance == VK_NULL_HANDLE)
	{
		cout << "instance_commands failed - instance is NULL" << endl;
		return false;
	}

#define INSTANCE_COMMANDS(name)											\
	name = (PFN_##name)vkGetInstanceProcAddr(instance, #name);			\
	if (!name)															\
	{																	\
		cout << "INSTANCE_COMMAND failed: " << #name << endl;			\
		return false;													\
	}


	for (const auto& i : extensions)
	{

#define INSTANCE_EXTENSION_COMMANDS(name, i)										\
		name = (PFN_##name)vkGetInstanceProcAddr(instance, #name);					\
		if (!name)																	\
		{																			\
			cout << "INSTANCE_EXTENSION_COMMAND failed: " << #name << endl;			\
			return false;															\
		}		

	}

#include"vulkan functions.inl"

	return true;
}




bool device_commmands(const VkDevice &device, const vector<const char*> &extensions)
{
	if (device == VK_NULL_HANDLE)
	{
		cout << "device_commmands failed - device is NULL" << endl;
		return false;
	}

#define DEVICE_COMMANDS(name)											\
	name = (PFN_##name)vkGetDeviceProcAddr(device, #name);				\
	if (!name)															\
	{																	\
		cout << "DEVICE_COMMAND failed: " << #name << endl;				\
		return false;													\
	}

	for (const auto &i : extensions)
	{

#define DEVICE_EXTENSION_COMMANDS(name, i)											\
		name = (PFN_##name)vkGetDeviceProcAddr(device, #name);						\
		if (!name)																	\
		{																			\
			cout << "DEVICE_EXTENSION_COMMAND failed: " << #name << endl;			\
			return false;															\
		}		

	}

#include"vulkan functions.inl"

	return true;
}




bool check_extension(const char* extension, const vector<VkExtensionProperties> &extension_properties)
{
	for (const auto& i : extension_properties)
	{
		if (string(extension) == string(i.extensionName))
		{
			return true;
		}
	}

	cout << extension << " is not a supported extension." << endl;

	return false;
}




bool check_layer(const char* layer, const vector<VkLayerProperties> &layer_properties)
{
	for (const auto& i : layer_properties)
	{
		if (string(layer) == string(i.layerName))
		{
			return true;
		}
	}

	cout << layer << " is not a supported layer." << endl;

	return false;
}




bool check_queue(const VkQueueFlags &flags, const VkQueueFamilyProperties2 &queue_family_properties)
{
	if (queue_family_properties.queueFamilyProperties.queueFlags & flags)
	{
		return true;
	}

	return false;
}




bool get_physical_device_surface_support_KHR(const VkPhysicalDevice &physical_device,
											 const VkSurfaceKHR		&surface,
											 const size_t			&count,
											 const uint32_t			&graphics_index,		//Queue family index for graphics 
												   uint32_t			&presentation_index)	//Queue family index for presentation
{
	//count is the number of queue family indexes.

	VkResult result    = VK_SUCCESS;
	VkBool32 supported = VK_TRUE;

	result = vkGetPhysicalDeviceSurfaceSupportKHR(physical_device, graphics_index, surface, &supported);

	if (result != VK_SUCCESS)
	{
		cout << "vkGetPhysicalDeviceSurfaceSupportKHR failed. " << endl;
		return false;
	}

	if (supported == VK_TRUE)
	{
		if (get_physical_device_presentation_support_KHR(physical_device, graphics_index))
		{
			presentation_index = graphics_index;
			return true;
		}
	}

	for (uint32_t i = 0; i < count; i++)
	{
		result = vkGetPhysicalDeviceSurfaceSupportKHR(physical_device, i, surface, &supported);

		if (result != VK_SUCCESS)
		{
			cout << "vkGetPhysicalDeviceSurfaceSupportKHR failed. " << endl;
			return false;
		}

		if (supported == VK_TRUE)
		{
			if (get_physical_device_presentation_support_KHR(physical_device, i))
			{
				presentation_index = i;
				return true;
			}
		}
	}

	cout << "Presentation is not supported." << endl;

	return false;
}




bool get_physical_device_surface_support_KHR(const VkPhysicalDevice &physical_device,
											 const VkSurfaceKHR		&surface,
												   uint32_t			 queue_family_index)
{
	VkResult result	   = VK_SUCCESS;
	VkBool32 supported = VK_TRUE;

	result = vkGetPhysicalDeviceSurfaceSupportKHR(physical_device, queue_family_index, surface, &supported);
	if (result != VK_SUCCESS)
	{
		cout << "vkGetPhysicalDeviceSurfaceSupportKHR failed." << endl;
		return false;
	}
	if (supported == VK_TRUE)
	{
		return true;
	}

	return false;
}




bool get_physical_device_presentation_support_KHR(const VkPhysicalDevice &physical_device, const uint32_t &queue_family_index)
{
	VkBool32 supported = VK_TRUE;

#ifdef _WIN32

	supported = vkGetPhysicalDeviceWin32PresentationSupportKHR(physical_device, queue_family_index);

	if (supported == VK_TRUE)
	{
		return true;
	}

#else

	cout << "Needs get_physical_device_presentation_support_KHR for OS." << endl;

#endif 

	return false;
}




bool enumerate_instance_extension_properties(vector<VkExtensionProperties> &extension_properties)
{
	VkResult result = VK_SUCCESS;
	uint32_t count  = 0;

	result = vkEnumerateInstanceExtensionProperties(VK_NULL_HANDLE, &count, VK_NULL_HANDLE);

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkEnumerateInstanceExtensionProperties failed." << endl;
		return false;
	}

	extension_properties.resize(count);

	result = vkEnumerateInstanceExtensionProperties(VK_NULL_HANDLE, &count, extension_properties.data());

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkEnumerateInstanceExtensionProperties failed." << endl;
		return false;
	}

	return true;
}




bool enumerate_instance_layers_properties(vector<VkLayerProperties> &layer_properties)
{
	VkResult result = VK_SUCCESS;
	uint32_t count  = 0;

	vkEnumerateInstanceLayerProperties(&count, VK_NULL_HANDLE);

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkEnumerateInstanceLayerProperties failed." << endl;
		return false;
	}

	layer_properties.resize(count);

	result = vkEnumerateInstanceLayerProperties(&count, layer_properties.data());

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkEnumerateInstanceLayerProperties failed." << endl;
		return false;
	}

	return true;
}




bool enumerate_physical_devices(const VkInstance &instance, vector<VkPhysicalDevice> &physical_devices)
{
	VkResult result = VK_SUCCESS;
	uint32_t count  = VK_SUCCESS;

	result = vkEnumeratePhysicalDevices(instance, &count, VK_NULL_HANDLE);

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkEnumeratePhysicalDevices failed." << endl;
		return false;
	}

	physical_devices.resize(count);

	result = vkEnumeratePhysicalDevices(instance, &count, physical_devices.data());

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkEnumeratePhysicalDevices failed." << endl;
		return false;
	}

	return true;
}




bool enumerate_device_extension_properties(const VkPhysicalDevice &physical_device,
	vector<VkExtensionProperties>& extension_properties)
{
	VkResult result = VK_SUCCESS;
	uint32_t count  = 0;

	vkEnumerateDeviceExtensionProperties(physical_device, VK_NULL_HANDLE, &count, VK_NULL_HANDLE);

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkEnumerateDeviceExtensionProperties failed." << endl;
		return false;
	}

	extension_properties.resize(count);

	vkEnumerateDeviceExtensionProperties(physical_device, VK_NULL_HANDLE, &count, extension_properties.data());

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkEnumerateDeviceExtensionProperties failed." << endl;
		return false;
	}

	return true;
}




bool get_physical_device_queue_family_properties(const VkPhysicalDevice					&physical_device,
													   vector<VkQueueFamilyProperties2> &queue_family_properties)
{
	uint32_t count = 0;

	vkGetPhysicalDeviceQueueFamilyProperties2(physical_device, &count, VK_NULL_HANDLE);

	if (count == 0)
	{
		cout << "vkGetPhysicalDeviceQueueFamilyProperties failed." << endl;
		return false;
	}

	queue_family_properties.resize(count);

	for (auto& i : queue_family_properties)
	{
		i.sType = VK_STRUCTURE_TYPE_QUEUE_FAMILY_PROPERTIES_2;
		i.pNext = VK_NULL_HANDLE;
	}

	vkGetPhysicalDeviceQueueFamilyProperties2(physical_device, &count, queue_family_properties.data());

	if (count == 0)
	{
		cout << "vkGetPhysicalDeviceQueueFamilyProperties failed." << endl;
		return false;
	}

	return true;
}




bool get_physical_device_surface_formats_KHR(const VkPhysicalDevice			  &physical_device,
											 const VkSurfaceKHR				  &surface,
												   vector<VkSurfaceFormatKHR> &surface_formats)
{
	VkResult result = VK_SUCCESS;
	uint32_t count  = 0;

	result = vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device, surface, &count, VK_NULL_HANDLE);

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkGetPhysicalDeviceSurfaceFormatsKHR failed." << endl;
		return false;
	}

	surface_formats.resize(count);

	result = vkGetPhysicalDeviceSurfaceFormatsKHR(physical_device, surface, &count, surface_formats.data());

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkGetPhysicalDeviceSurfaceFormatsKHR failed." << endl;
		return false;
	}

	return true;
}




bool get_physical_device_surface_present_mode_KHR(const VkPhysicalDevice &physical_device,
	const VkSurfaceKHR& surface,
	vector<VkPresentModeKHR>& present_modes)
{
	VkResult result = VK_SUCCESS;
	uint32_t count = 0;

	result = vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, surface, &count, VK_NULL_HANDLE);

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkGetPhysicalDeviceSurfacePresentModesKHR failed." << endl;
		return false;
	}

	present_modes.resize(count);

	result = vkGetPhysicalDeviceSurfacePresentModesKHR(physical_device, surface, &count, present_modes.data());

	if (result != VK_SUCCESS || count == 0)
	{
		cout << "vkGetPhysicalDeviceSurfacePresentModesKHR failed." << endl;
		return false;
	}

	return true;
}




bool get_physical_device_surface_capabilities_KHR(const VkPhysicalDevice		 &physical_device,
												  const VkSurfaceKHR			 &surface,
														VkSurfaceCapabilitiesKHR &surface_capabilities)
{
	VkResult result = VK_SUCCESS;

	result = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physical_device, surface, &surface_capabilities);
	if (result != VK_SUCCESS)
	{
		cout << "vkGetPhysicalDeviceSurfaceCapabilitiesKHR failed: " << result << endl;		
		return false;
	}

	return true;
}




bool create_instance(VkInstance &instance, const vector<const char*> &extensions)
{
	VkResult result  = VK_SUCCESS;
	uint32_t version = VK_SUCCESS;




	// Check Extensions
	//------------------------------------------------------------------------------------------
	vector<VkExtensionProperties> instance_extension_properties;

	if (!enumerate_instance_extension_properties(instance_extension_properties))  return false;

	for (const auto &i : extensions)
	{
		if (!check_extension(i, instance_extension_properties)) return false;
	}

	//------------------------------------------------------------------------------------------




	VkApplicationInfo application_info =
	{
		VK_STRUCTURE_TYPE_APPLICATION_INFO,			//VkStructureType sType;
		VK_NULL_HANDLE,								//const void*     pNext;
		APPLICATION_NAME,							//const char*     pApplicationName;
		0,											//uint32_t        applicationVersion;
		ENGINE_NAME,								//const char*     pEngineName;
		0,											//uint32_t        engineVersion;
		VK_VERSION 									//uint32_t        apiVersion;
	};




#ifdef ENABLE_VALIDATION_LAYER

	vector<const char*> layers = { "VK_LAYER_KHRONOS_validation" };

	vector<VkLayerProperties> layer_properties;

	if (!enumerate_instance_layers_properties(layer_properties)) return false;

	for (const auto &i : layers)
	{
		if (!check_layer(i, layer_properties)) return false;;
	}

	VkInstanceCreateInfo instance_create_info =
	{
		VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,				//VkStructureType          sType;
		VK_NULL_HANDLE,										//const void*              pNext;
		0,													//VkInstanceCreateFlags    flags;
		&application_info,									//const VkApplicationInfo* pApplicationInfo;
		static_cast<uint32_t>(layers.size()),				//uint32_t                 enabledLayerCount;
		layers.data(),										//const char* const*       ppEnabledLayerNames;
		static_cast<uint32_t>(extensions.size()),			//uint32_t                 enabledExtensionCount;
		extensions.data()									//const char* const*       ppEnabledExtensionNames;
	};

#else

	VkInstanceCreateInfo instance_create_info =
	{
		VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,				//VkStructureType          sType;
		VK_NULL_HANDLE,										//const void*              pNext;
		0,													//VkInstanceCreateFlags    flags;
		&application_info,									//const VkApplicationInfo* pApplicationInfo;
		0,													//uint32_t                 enabledLayerCount;
		VK_NULL_HANDLE,										//const char* const*       ppEnabledLayerNames;
		static_cast<uint32_t>(extensions.size()),			//uint32_t                 enabledExtensionCount;
		extensions.data()									//const char* const*       ppEnabledExtensionNames;
	};

#endif // ENABLE_VALIDATION_LAYER

	result = vkCreateInstance(&instance_create_info, VK_NULL_HANDLE, &instance);

	if (result != VK_SUCCESS || instance == VK_NULL_HANDLE)
	{
		cout << "vkCreateInstance failed." << endl;
		return false;
	}

	return true;
}




void destroy_instance(VkInstance &instance)
{
	if (instance)
	{
		vkDestroyInstance(instance, VK_NULL_HANDLE);
		instance = VK_NULL_HANDLE;
	}
}




bool create_device(const VkPhysicalDevice				&physical_device,
				   const vector<VkDeviceQueueCreateInfo>&device_queue_create_infos,
				   const vector<const char*>			&extensions,
						 VkDevice						&device)
{
	VkResult result = VK_SUCCESS;




	// Check device extensions.
	//------------------------------------------------------------------------------------------------------------
	vector<VkExtensionProperties> device_extension_properties;

	if (!enumerate_device_extension_properties(physical_device, device_extension_properties)) return false;

	for (const auto& i : extensions)
	{
		if (!check_extension(i, device_extension_properties)) return false;
	}

	//------------------------------------------------------------------------------------------------------------




	VkPhysicalDeviceSynchronization2Features physical_device_sychronization_features =
	{
		 VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES,	//VkStructureType sType;
		 VK_NULL_HANDLE,												//void*           pNext;
		 VK_TRUE,														//VkBool32        synchronization2;
	};

	VkPhysicalDeviceDynamicRenderingFeatures physical_device_dynamic_rendering_features =
	{
		VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES,	//VkStructureType sType;
		&physical_device_sychronization_features,						//void*           pNext;
		VK_TRUE															//VkBool32        dynamicRendering;
	};

	VkDeviceCreateInfo device_create_info =
	{
		VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,						//VkStructureType                 sType;
		&physical_device_dynamic_rendering_features,				//const void*                     pNext;
		0,															//VkDeviceCreateFlags             flags;
		static_cast<uint32_t>(device_queue_create_infos.size()),	//uint32_t                        queueCreateInfoCount;
		device_queue_create_infos.data(),							//const VkDeviceQueueCreateInfo*  pQueueCreateInfos;
		0,															//uint32_t                        enabledLayerCount;
		VK_NULL_HANDLE,												//const char* const*              ppEnabledLayerNames;
		static_cast<uint32_t>(extensions.size()),					//uint32_t                        enabledExtensionCount;
		extensions.data(),											//const char* const*              ppEnabledExtensionNames;
		VK_NULL_HANDLE												//const VkPhysicalDeviceFeatures* pEnabledFeatures;
	};

	result = vkCreateDevice(physical_device, &device_create_info, VK_NULL_HANDLE, &device);

	if (result != VK_SUCCESS || device == VK_NULL_HANDLE)
	{
		cout << "vkCreateDevice failed." << endl;
		return false;
	}

	return true;
}




void destroy_device(VkDevice &device)
{
	if (device)
	{
		vkDestroyDevice(device, VK_NULL_HANDLE);
		device = VK_NULL_HANDLE;
	}
}




bool create_surface(const VkInstance& instance, const Window &window, VkSurfaceKHR& surface)
{
	VkResult result = VK_SUCCESS;




#ifdef _WIN32

	VK_SURFACE_CREATE_INFO_KHR vk_surface_create_info_KHR =
	{
		 VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR,		//VkStructureType              sType;
		 VK_NULL_HANDLE,										//const void*                  pNext;
		 0,														//VkWin32SurfaceCreateFlagsKHR flags;
		 window.instance,										//HINSTANCE                    hinstance;
		 window.hwnd											//HWND                         hwnd;
	};

#endif // _WIN32




	result = VK_CREATE_SURFACE_KHR(instance, &vk_surface_create_info_KHR, VK_NULL_HANDLE, &surface);

	if (result != VK_SUCCESS || surface == VK_NULL_HANDLE)
	{
		cout << "VK_CREATE_SURFACE_KHR failed." << endl;
		return false;
	}

	return true;
}




void destroy_surface(const VkInstance &instance, VkSurfaceKHR &surface)
{
	if (surface)
	{
		vkDestroySurfaceKHR(instance, surface, VK_NULL_HANDLE);
		surface = VK_NULL_HANDLE;
	}
}




bool create_swapchain(const VkDevice &device, const VkSwapchainCreateInfoKHR &swapchain_create_info_KHR, VkSwapchainKHR &swapchain)
{
	VkResult result = VK_SUCCESS;

	result = vkCreateSwapchainKHR(device, &swapchain_create_info_KHR, VK_NULL_HANDLE, &swapchain);

	if (result != VK_SUCCESS || swapchain == VK_NULL_HANDLE)
	{
		cout << "vkCreateSwapchainKHR failed." << endl;
		return false;
	}

	return true;
}




void destroy_swapchain(const VkDevice &device, VkSwapchainKHR &swapchain)
{
	if (swapchain)
	{
		vkDestroySwapchainKHR(device, swapchain, VK_NULL_HANDLE);
		swapchain = VK_NULL_HANDLE;
	}
}




bool create_command_pool(const VkDevice &device, const VkCommandPoolCreateInfo &command_pool_create_info, VkCommandPool &command_pool)
{
	VkResult result = VK_SUCCESS;

	result = vkCreateCommandPool(device, &command_pool_create_info, VK_NULL_HANDLE, &command_pool);

	if (result != VK_SUCCESS || command_pool == VK_NULL_HANDLE)
	{
		cout << "vkCreateCommandPool failed." << endl;
		return false;
	}

	return true;
}




void destroy_command_pool(const VkDevice &device, VkCommandPool &command_pool)
{
	if (command_pool)
	{
		vkDestroyCommandPool(device, command_pool, VK_NULL_HANDLE);
		command_pool = VK_NULL_HANDLE;
	}
}




//VK_SEMAPHORE_TYPE_BINARY is the default type semaphore if VkSemaphoreCreateInfo is not part of the pNext chain.
bool create_semaphore(const VkDevice &device, VkSemaphore &semaphore)
{
	VkResult result = VK_SUCCESS;

	VkSemaphoreCreateInfo semaphore_create_info =
	{
		VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,		//VkStructureType        sType;
		VK_NULL_HANDLE,									//const void*            pNext;
		0												//VkSemaphoreCreateFlags flags;
	};

	result = vkCreateSemaphore(device, &semaphore_create_info, VK_NULL_HANDLE, &semaphore);
	if (result != VK_SUCCESS || semaphore == VK_NULL_HANDLE)
	{
		cout << "vkCreateSemaphore failed." << endl;
		return false;
	}

	return true;
}




void destroy_semaphore(const VkDevice &device, VkSemaphore &semaphore)
{
	if (semaphore)
	{
		vkDestroySemaphore(device, semaphore, VK_NULL_HANDLE);
		semaphore = VK_NULL_HANDLE;
	}
}




bool create_fence(const VkDevice &device, VkFence &fence)
{
	VkResult result = VK_SUCCESS;

	VkFenceCreateInfo fence_create_info =
	{
		VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,		//VkStructureType    sType;
		VK_NULL_HANDLE,								//const void*        pNext;
		VK_FENCE_CREATE_SIGNALED_BIT 				//VkFenceCreateFlags flags;
	};

	result = vkCreateFence(device, &fence_create_info, VK_NULL_HANDLE, &fence);
	if (result != VK_SUCCESS || fence == VK_NULL_HANDLE)
	{
		cout << "vkCreateFence failed." << endl;
		return false;
	}

	return true;
}




void destroy_fence(const VkDevice &device, VkFence &fence)
{
	if (fence)
	{
		vkDestroyFence(device, fence, VK_NULL_HANDLE);
		fence = VK_NULL_HANDLE;
	}
}




bool create_shader_module(const VkDevice &device, VkShaderModule &shader, const char* file_name)
{
	VkResult result    = VK_SUCCESS;
	size_t	 file_size = 0;

	vector<char> data;

	ifstream file(file_name, std::ios::binary | std::ios::ate);

	if (!file.is_open())
	{
		cout << "Failed to import " << file_name << endl;
		return false;
	}

	file_size = static_cast<size_t>(file.tellg());

	data.resize(file_size);

	file.seekg(0);

	file.read(data.data(), file_size);




	VkShaderModuleCreateInfo shader_module_create_info =
	{
		VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,		//VkStructureType           sType;
		VK_NULL_HANDLE,										//const void*               pNext;
		0,													//VkShaderModuleCreateFlags flags;
		data.size(),										//size_t                    codeSize;
		reinterpret_cast<const uint32_t*>(data.data())		//const uint32_t*           pCode;
	};

	result = vkCreateShaderModule(device, &shader_module_create_info, VK_NULL_HANDLE, &shader);
	if (result != VK_SUCCESS)
	{
		cout << "vkCreateShaderModule failed." << endl;
		return false;
	}

	return true;
}




void destroy_shader_module(const VkDevice &device, VkShaderModule &shader)
{
	if (shader)
	{
		vkDestroyShaderModule(device, shader, VK_NULL_HANDLE);
		shader = VK_NULL_HANDLE;
	}
}




bool create_pipeline_layout(const VkDevice &device, VkPipelineLayout &pipeline_layout)
{
	VkResult result = VK_SUCCESS;

	VkPipelineLayoutCreateInfo pipeline_layout_create_info =
	{
		VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,		//VkStructureType              sType;
		VK_NULL_HANDLE,										//const void*                  pNext;
		0,													//VkPipelineLayoutCreateFlags  flags;
		0,													//uint32_t                     setLayoutCount;
		VK_NULL_HANDLE,										//const VkDescriptorSetLayout* pSetLayouts;
		0,													//uint32_t                     pushConstantRangeCount;
		VK_NULL_HANDLE										//const VkPushConstantRange*   pPushConstantRanges;
	};

	result = vkCreatePipelineLayout(device, &pipeline_layout_create_info, VK_NULL_HANDLE, &pipeline_layout);
	if (result != VK_SUCCESS)
	{
		cout << "vkCreatePipelineLayout failed." << endl;
		return false;
	}

	return true;
}




void destroy_pipeline_layout(const VkDevice &device, VkPipelineLayout &pipeline_layout)
{
	if (pipeline_layout)
	{
		vkDestroyPipelineLayout(device, pipeline_layout, VK_NULL_HANDLE);
		pipeline_layout = VK_NULL_HANDLE;
	}
}




bool create_graphics_pipeline(const VkDevice								  &device,
							  const vector<VkPipelineShaderStageCreateInfo>   &shader_stages,
							  const vector<VkVertexInputBindingDescription>   &vertex_input_bindings,
							  const vector<VkVertexInputAttributeDescription> &vertex_input_attributes,
							  const VkPipelineCache						      &pipeline_cache,
							  const VkViewport							      &viewport,
							  const VkFormat							      &surface_format,
							  const VkPipelineLayout					      &pipeline_layout,
									VkPipeline							      &pipeline)
{
	VkResult result = VK_SUCCESS;




	// Vertex
	//-------------------------------------------------------------------------------------------------------------------

	VkPipelineVertexInputStateCreateInfo pipeline_vertex_input_state_create_info =
	{
		VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,	//VkStructureType                          sType;
		VK_NULL_HANDLE,												//const void*                              pNext;
		0,															//VkPipelineVertexInputStateCreateFlags    flags;
		static_cast<uint32_t>(vertex_input_bindings.size()),		//uint32_t                                 vertexBindingDescriptionCount;
		vertex_input_bindings.data(),								//const VkVertexInputBindingDescription*   pVertexBindingDescriptions;
		static_cast<uint32_t>(vertex_input_attributes.size()),		//uint32_t                                 vertexAttributeDescriptionCount;
		vertex_input_attributes.data(),								//const VkVertexInputAttributeDescription* pVertexAttributeDescriptions;
	};

	//-------------------------------------------------------------------------------------------------------------------




	// assembly
	//-------------------------------------------------------------------------------------------------------------------

	VkPipelineInputAssemblyStateCreateInfo pipeline_input_assemly_state_create_info =
	{
		VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,	//VkStructureType                         sType;
		VK_NULL_HANDLE,													//const void*                             pNext;
		0,																//VkPipelineInputAssemblyStateCreateFlags flags;
		VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,							//VkPrimitiveTopology                     topology;
		VK_FALSE														//VkBool32                                primitiveRestartEnable;
	};

	//-------------------------------------------------------------------------------------------------------------------




	// tessellation
	//-------------------------------------------------------------------------------------------------------------------

	//VkPipelineTessellationStateCreateInfo

	//-------------------------------------------------------------------------------------------------------------------




	// viewport
	//-------------------------------------------------------------------------------------------------------------------

	VkOffset2D offset = {};
	//int32_t x;
	//int32_t y;
	

	VkExtent2D extent =
	{
		static_cast<uint32_t>(viewport.width),			//uint32_t width;
		static_cast<uint32_t>(viewport.height)			//uint32_t height;
	};

	VkRect2D scissor =
	{
		offset,			//VkOffset2D offset;
		extent			//VkExtent2D extent;
	};

	VkPipelineViewportStateCreateInfo pipeline_viewport_state_create_info =
	{
		VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,			//VkStructureType                    sType;
		VK_NULL_HANDLE,													//const void*                        pNext;
		0,																//VkPipelineViewportStateCreateFlags flags;
		1,																//uint32_t                           viewportCount;
		&viewport,														//const VkViewport*                  pViewports;
		1,																//uint32_t                           scissorCount;
		&scissor														//const VkRect2D*                    pScissors;
	};

	//-------------------------------------------------------------------------------------------------------------------




	// rasterization
	//-------------------------------------------------------------------------------------------------------------------

	VkPipelineRasterizationStateCreateInfo pipeline_rasterization_state_create_info =
	{
		VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,	 //VkStructureType                         sType;
		VK_NULL_HANDLE,												 //const void*                             pNext;
		0,															 //VkPipelineRasterizationStateCreateFlags flags;
		VK_FALSE,													 //VkBool32                                depthClampEnable;
		VK_FALSE,													 //VkBool32                                rasterizerDiscardEnable;
		VK_POLYGON_MODE_FILL,										 //VkPolygonMode                           polygonMode;
		VK_CULL_MODE_BACK_BIT ,										 //VkCullModeFlags                         cullMode;
		VK_FRONT_FACE_CLOCKWISE,									 //VkFrontFace                             frontFace;
		VK_FALSE,													 //VkBool32                                depthBiasEnable;
		0.0f,														 //float                                   depthBiasConstantFactor;
		0.0f,														 //float                                   depthBiasClamp;
		0.0f,														 //float                                   depthBiasSlopeFactor;
		1.0f														 //float                                   lineWidth;
	};

	//-------------------------------------------------------------------------------------------------------------------




	// multisample
	//-------------------------------------------------------------------------------------------------------------------

	VkPipelineMultisampleStateCreateInfo pipeline_multisample_state_create_info =
	{
		VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,	//VkStructureType                       sType;
		VK_NULL_HANDLE,												//const void*                           pNext;
		0,															//VkPipelineMultisampleStateCreateFlags flags;
		VK_SAMPLE_COUNT_1_BIT,										//VkSampleCountFlagBits                 rasterizationSamples;
		VK_FALSE,													//VkBool32                              sampleShadingEnable;
		0,															//float                                 minSampleShading;
		VK_NULL_HANDLE,												//const VkSampleMask*                   pSampleMask;
		VK_FALSE,													//VkBool32                              alphaToCoverageEnable;
		VK_FALSE													//VkBool32                              alphaToOneEnable;
	};

	//-------------------------------------------------------------------------------------------------------------------




	// depth stencil
	//-------------------------------------------------------------------------------------------------------------------

	//VkPipelineDepthStencilStateCreateInfo

	//-------------------------------------------------------------------------------------------------------------------




	// color blend
	//-------------------------------------------------------------------------------------------------------------------

	VkPipelineColorBlendAttachmentState pipeline_color_blend_attachment_state =
	{
		VK_TRUE,											//VkBool32      blendEnable;
		VK_BLEND_FACTOR_SRC_ALPHA,							//VkBlendFactor srcColorBlendFactor;
		VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,				//VkBlendFactor dstColorBlendFactor;
		VK_BLEND_OP_ADD,									//VkBlendOp     colorBlendOp;
		VK_BLEND_FACTOR_ONE,								//VkBlendFactor srcAlphaBlendFactor;
		VK_BLEND_FACTOR_ZERO,								//VkBlendFactor dstAlphaBlendFactor;
		VK_BLEND_OP_ADD,									//VkBlendOp     alphaBlendOp;
		//VkColorComponentFlags colorWriteMask;
		VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT
	};

	vector<VkPipelineColorBlendAttachmentState> color_blend_attachments = { pipeline_color_blend_attachment_state };

	VkPipelineColorBlendStateCreateInfo pipeline_color_blend_state_create_info =
	{
		VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,	//VkStructureType                            sType;
		VK_NULL_HANDLE,												//const void*                                pNext;
		0,															//VkPipelineColorBlendStateCreateFlags       flags;
		VK_FALSE,													//VkBool32                                   logicOpEnable;
		VK_LOGIC_OP_CLEAR,											//VkLogicOp                                  logicOp;
		static_cast<uint32_t>(color_blend_attachments.size()),		//uint32_t                                   attachmentCount;
		color_blend_attachments.data(),								//const VkPipelineColorBlendAttachmentState* pAttachments;
		{0.0f, 0.0f, 0.0f, 0.0f}									//float                                      blendConstants[4];
	};

	//-------------------------------------------------------------------------------------------------------------------




	// dynamic state
	//-------------------------------------------------------------------------------------------------------------------

	vector<VkDynamicState> dynamic_states = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };

	VkPipelineDynamicStateCreateInfo pipeline_dynamic_state_create_info =
	{
		VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,		//VkStructureType                   sType;
		VK_NULL_HANDLE,												//const void*                       pNext;
		0,															//VkPipelineDynamicStateCreateFlags flags;
		static_cast<uint32_t>(dynamic_states.size()),				//uint32_t                          dynamicStateCount;
		dynamic_states.data()										//const VkDynamicState*             pDynamicStates;
	};

	//-------------------------------------------------------------------------------------------------------------------




	// dynamic rendering extension
	VkPipelineRenderingCreateInfo pipeline_rendering_create_info =
	{
		VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,		//VkStructureType sType;
		VK_NULL_HANDLE,											//const void*     pNext;
		0,														//uint32_t        viewMask;
		1,														//uint32_t        colorAttachmentCount;
		&surface_format,										//const VkFormat* pColorAttachmentFormats;
		VK_FORMAT_UNDEFINED,									//VkFormat        depthAttachmentFormat;
		VK_FORMAT_UNDEFINED										//VkFormat        stencilAttachmentFormat;
	};

	VkGraphicsPipelineCreateInfo graphics_pipeline_create_info =
	{
		VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,	//VkStructureType                               sType;
		&pipeline_rendering_create_info,					//const void*                                   pNext;
		0,													//VkPipelineCreateFlags                         flags;
		static_cast<uint32_t>(shader_stages.size()),		//uint32_t                                      stageCount;
		shader_stages.data(),								//const VkPipelineShaderStageCreateInfo*        pStages;
		&pipeline_vertex_input_state_create_info,			//const VkPipelineVertexInputStateCreateInfo*   pVertexInputState;
		&pipeline_input_assemly_state_create_info,			//const VkPipelineInputAssemblyStateCreateInfo* pInputAssemblyState;
		VK_NULL_HANDLE,										//const VkPipelineTessellationStateCreateInfo*  pTessellationState;
		&pipeline_viewport_state_create_info,				//const VkPipelineViewportStateCreateInfo*      pViewportState;
		&pipeline_rasterization_state_create_info,			//const VkPipelineRasterizationStateCreateInfo* pRasterizationState;
		&pipeline_multisample_state_create_info,			//const VkPipelineMultisampleStateCreateInfo*   pMultisampleState;
		VK_NULL_HANDLE,										//const VkPipelineDepthStencilStateCreateInfo*  pDepthStencilState;
		&pipeline_color_blend_state_create_info,			//const VkPipelineColorBlendStateCreateInfo*    pColorBlendState;
		&pipeline_dynamic_state_create_info,				//const VkPipelineDynamicStateCreateInfo*       pDynamicState;
		pipeline_layout,									//VkPipelineLayout                              layout;
		VK_NULL_HANDLE,										//VkRenderPass                                  renderPass;
		0,													//uint32_t                                      subpass;
		VK_NULL_HANDLE,										//VkPipeline                                    basePipelineHandle;
		-1													//int32_t                                       basePipelineIndex;
	};

	result = vkCreateGraphicsPipelines(device, pipeline_cache, 1, &graphics_pipeline_create_info, VK_NULL_HANDLE, &pipeline);
	if (result != VK_SUCCESS)
	{
		cout << "vkCreateGraphicsPipelines failed." << endl;
		return false;
	}

	return true;
}




void destroy_pipeline(const VkDevice &device, VkPipeline &pipeline)
{
	if (pipeline)
	{
		vkDestroyPipeline(device, pipeline, VK_NULL_HANDLE);
		pipeline = VK_NULL_HANDLE;
	}
}




bool create_image_view(const VkDevice &device, const VkImage &image, const VkFormat &format, VkImageView &image_view)
{
	VkResult result = VK_SUCCESS;

	VkImageViewCreateInfo image_view_create_info =
	{
		VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,		 //VkStructureType            sType;
		VK_NULL_HANDLE,									 //const void*                pNext;
		0,												 //VkImageViewCreateFlags     flags;
		image,											 //VkImage                    image;
		VK_IMAGE_VIEW_TYPE_2D,							 //VkImageViewType            viewType;
		format,											 //VkFormat                   format;

		{												 //VkComponentMapping components;
			VK_COMPONENT_SWIZZLE_IDENTITY,				 //VkComponentSwizzle r;
			VK_COMPONENT_SWIZZLE_IDENTITY,				 //VkComponentSwizzle g;
			VK_COMPONENT_SWIZZLE_IDENTITY,				 //VkComponentSwizzle b;
			VK_COMPONENT_SWIZZLE_IDENTITY				 //VkComponentSwizzle a;
		},

		{												 //VkImageSubresourceRange subresourceRange;
			VK_IMAGE_ASPECT_COLOR_BIT,					 //VkImageAspectFlags      aspectMask;
			0,											 //uint32_t                baseMipLevel;
			1,											 //uint32_t                levelCount;
			0,											 //uint32_t                baseArrayLayer;
			1											 //uint32_t                layerCount;
		}
	};

	result = vkCreateImageView(device, &image_view_create_info, VK_NULL_HANDLE, &image_view);
	if (result != VK_SUCCESS)
	{
		cout << "vkCreateImageView failed." << endl;
		return false;
	}

	return true;
}




void destroy_image_view(const VkDevice &device, VkImageView &image_view)
{
	if (image_view)
	{
		vkDestroyImageView(device, image_view, VK_NULL_HANDLE);
		image_view = VK_NULL_HANDLE;
	}
}




bool create_buffer(const VkDevice &device, const VkDeviceSize &size, const VkBufferUsageFlags &usage_flags, VkBuffer &buffer)
{
	VkResult result = VK_SUCCESS;

	VkBufferCreateInfo buffer_create_info =
	{
		VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,		//VkStructureType     sType;
		VK_NULL_HANDLE,								//const void*         pNext;
		0,											//VkBufferCreateFlags flags;
		size,										//VkDeviceSize        size;		
		usage_flags,								//VkBufferUsageFlags  usage;
		VK_SHARING_MODE_EXCLUSIVE,					//VkSharingMode       sharingMode;
		0,											//uint32_t            queueFamilyIndexCount;
		0											//const uint32_t*     pQueueFamilyIndices;
	};

	result = vkCreateBuffer(device, &buffer_create_info, VK_NULL_HANDLE, &buffer);

	if (result != VK_SUCCESS)
	{
		cout << "vkCreateBuffer failed: " << result << endl;
		return false;
	}

	return true; 
}




void destroy_buffer(const VkDevice &device, VkBuffer &buffer)
{
	if (buffer)
	{
		vkDestroyBuffer(device, buffer, VK_NULL_HANDLE);
		buffer = VK_NULL_HANDLE;
	}
}




bool allocate_command_buffers(const VkDevice				    &device,
							  const VkCommandBufferAllocateInfo &command_buffer_allocate_info,
									vector<VkCommandBuffer>	    &command_buffers)
{
	VkResult result = VK_SUCCESS;

	result = vkAllocateCommandBuffers(device, &command_buffer_allocate_info, command_buffers.data());
	if (result != VK_SUCCESS)
	{
		cout << "vkAllocateCommandBuffers failed." << endl;
		return false;
	}

	for (const auto& i : command_buffers)
	{
		if (i == VK_NULL_HANDLE)
		{
			cout << "vkAllocateCommandBuffers failed." << endl;
			return false;
		}
	}

	return true;
}




void free_command_buffers(const VkDevice &device, const VkCommandPool &command_pool, vector<VkCommandBuffer> &command_buffers)
{
	uint32_t count = static_cast<uint32_t>(command_buffers.size());

	if (count > 0)
	{
		vkFreeCommandBuffers(device, command_pool, count, command_buffers.data());
	}
}




bool allocate_memory(const VkDevice &device, const VkBuffer &buffer, const VkMemoryPropertyFlags &memory_property_flags, VkDeviceMemory &device_memory)
{
	VkResult result				   = VK_SUCCESS;
	bool	 memory_type_condition = false;
	uint32_t memory_type_index	   = UINT32_MAX;

	VkMemoryRequirements memory_requirements = {};


	VkPhysicalDeviceMemoryProperties2 physical_device_memory_properties =
	{
		VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MEMORY_PROPERTIES_2
	};


	vkGetBufferMemoryRequirements(vk::device, buffer, &memory_requirements);

	vkGetPhysicalDeviceMemoryProperties2(vk::physical_device, &physical_device_memory_properties);

	
	for (uint32_t i = 0; i < physical_device_memory_properties.memoryProperties.memoryTypeCount; i++)	{		
		
		if ((memory_requirements.memoryTypeBits & (1 << i)) &&
			(physical_device_memory_properties.memoryProperties.memoryTypes[i].propertyFlags & memory_property_flags) == memory_property_flags)
		{			
			memory_type_index	  = i;
			memory_type_condition = true;
			break;
		}
	}
	
	if (memory_type_condition == false || memory_type_index == UINT32_MAX)
	{
		cout << "allocate_memory failed: Memory Type Failed." << endl;
		return false;
	}

	VkMemoryAllocateInfo memory_allocate_info =
	{
		VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,			//VkStructureType sType;
		VK_NULL_HANDLE,									//const void*     pNext;
		memory_requirements.size,						//VkDeviceSize    allocationSize;
		memory_type_index								//uint32_t        memoryTypeIndex;
	};

	result = vkAllocateMemory(device, &memory_allocate_info, VK_NULL_HANDLE, &device_memory);
	if (result != VK_SUCCESS)
	{
		cout << "vkAllocateMemory failed: " << result << endl;
		return false;
	}

	return true;
}




void free_memory(const VkDevice &device, VkDeviceMemory &device_memory)
{
	if (device_memory)
	{
		vkFreeMemory(device, device_memory, VK_NULL_HANDLE);
		device_memory = VK_NULL_HANDLE;
	}
}




bool bind_buffer_memory(const VkDevice &device, const VkBuffer &buffer, const VkDeviceMemory &device_memory)
{
	VkResult result = VK_SUCCESS;

	result = vkBindBufferMemory(device, buffer, device_memory, 0);

	if (result != VK_SUCCESS)
	{
		cout << "vkBindBufferMemory failed: " << result << endl;
		return false;
	}

	return true;
}




bool get_instance_version(uint32_t &version)
{
	VkResult result = VK_SUCCESS;

	result = vkEnumerateInstanceVersion(&version);
	if (result != VK_SUCCESS)
	{
		cout << "vkEnumerateInstanceVersion failed: " << result << endl;
		return false;
	}

	return true;
}




void get_device_queue(const VkDevice &device, const uint32_t &index, VkQueue &queue)
{
	vkGetDeviceQueue(device, index, 0, &queue);
}




bool get_swapchain_images_KHR(const VkDevice &device, const VkSwapchainKHR &swapchain, vector<VkImage> &images)
{
	VkResult result = VK_SUCCESS;
	uint32_t count  = 0;

	result = vkGetSwapchainImagesKHR(device, swapchain, &count, VK_NULL_HANDLE);
	if (count == 0 || result != VK_SUCCESS)
	{
		cout << "vkGetSwapchainImagesKHR failed." << endl;
		return false;
	}

	images.resize(count);

	result = vkGetSwapchainImagesKHR(device, swapchain, &count, images.data());
	if (count == 0 || result != VK_SUCCESS)
	{
		cout << "vkGetSwapchainImagesKHR failed." << endl;
		return false;
	}

	return true;
}




bool acquire_next_image_KHR(const VkDevice		 &device,
							const VkSwapchainKHR &swapchain,
							const VkSemaphore	 &semaphore,
							const VkFence		 &fence,
								  uint32_t		 &image_index)
{
	VkResult result = VK_SUCCESS;

	result = vkAcquireNextImageKHR(device, swapchain, UINT64_MAX, semaphore, fence, &image_index);
	if (result != VK_SUCCESS)
	{
		cout << "vkAcquireNextImageKHR failed." << endl;
		return false;
	}

	return true;
}




bool queue_submit(const VkQueue &queue, const vector<VkSubmitInfo2> &submit_infos, const VkFence &fence)
{
	VkResult result = VK_SUCCESS;

	result = vkQueueSubmit2(queue, static_cast<uint32_t>(submit_infos.size()), submit_infos.data(), fence);
	if (result != VK_SUCCESS)
	{
		cout << "vkQueueSubmit2 failed." << endl;
		return false;
	}

	return true;
}




bool queue_present_KHR(const VkQueue &queue, const VkPresentInfoKHR &present_info_KHR)
{
	VkResult result = VK_SUCCESS;

	result = vkQueuePresentKHR(queue, &present_info_KHR);

	if (result != VK_SUCCESS)
	{
		cout << "vkQueuePresentKHR failed: " << result << endl;
		return false;
	}

	return result;
}




bool queue_wait_idle(const VkQueue &queue)
{
	VkResult result = VK_SUCCESS;

	result = vkQueueWaitIdle(queue);
	if (result != VK_SUCCESS)
	{
		cout << "vkQueueWaitIdle: " << result << endl;
		return false;
	}

	return true;
}




bool wait_for_fence(const VkDevice &device, const VkFence &fence)
{
	VkResult result = VK_SUCCESS;

	result = vkWaitForFences(device, 1, &fence, VK_TRUE, 10000000000);
	if (result != VK_SUCCESS)
	{
		cout << "vkWaitForFences failed." << endl;
		return false;
	}

	return true;
}




bool wait_for_fences(const VkDevice &device, const vector<VkFence> &fences)
{
	VkResult result = VK_SUCCESS;

	result = vkWaitForFences(device, static_cast<uint32_t>(fences.size()), fences.data(), VK_TRUE, 10000000000);
	if (result != VK_SUCCESS)
	{
		cout << "vkWaitForFences failed." << endl;
		return false;
	}

	return true;
}




//VK_SEMAPHORE_TYPE_BINARY is the default type semaphore if VkSemaphoreCreateInfo is not part of the pNext chain.
bool wait_semaphores(const VkDevice &device, const vector<VkSemaphore> &semaphores)
{
	VkResult result = VK_SUCCESS;

	VkSemaphoreWaitInfo semaphore_wait_info =
	{
		VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO,			//VkStructureType      sType;
		VK_NULL_HANDLE,									//const void*          pNext;
		0,												//VkSemaphoreWaitFlags flags;
		static_cast<uint32_t>(semaphores.size()),		//uint32_t             semaphoreCount;
		semaphores.data(),								//const VkSemaphore*   pSemaphores;
		VK_NULL_HANDLE									//const uint64_t*      pValues;
	};

	return true;
}




bool reset_fence(const VkDevice &device, const VkFence &fence)
{
	VkResult result = VK_SUCCESS;

	result = vkResetFences(device, 1, &fence);
	if (result != VK_SUCCESS)
	{
		cout << "vkResetFences failed." << endl;
		return false;
	}

	return true;
}




bool cmd_begin_command_buffer(const VkCommandBuffer &command_buffer)
{
	VkResult result = VK_SUCCESS;

	VkCommandBufferBeginInfo command_buffer_begin_info =
	{
		VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,		//VkStructureType                          sType;
		VK_NULL_HANDLE,										//const void*                              pNext;
		0,													//VkCommandBufferUsageFlags                flags;
		VK_NULL_HANDLE										//const VkCommandBufferInheritanceInfo*    pInheritanceInfo;
	};

	result = vkBeginCommandBuffer(command_buffer, &command_buffer_begin_info);
	if (result != VK_SUCCESS)
	{
		cout << "vkBeginCommandBuffer failed." << endl;
		return false;
	}

	return true;
}




bool cmd_end_command_buffer(const VkCommandBuffer &command_buffer)
{
	VkResult result = VK_SUCCESS;

	result = vkEndCommandBuffer(command_buffer);
	if (result != VK_SUCCESS)
	{
		cout << "vkEndCommandBuffer failed." << endl;
		return false;
	}

	return true;
}




void cmd_begin_rendering(const VkCommandBuffer &command_buffer, const VkExtent2D &extent, const VkImageView &image_view)
{
	VkOffset2D offset = {};	
	//int32_t x;
	//int32_t y;
	

	VkRect2D render_area =
	{
		offset,				//VkOffset2D offset;
		extent				//VkExtent2D extent;
	};

	VkClearValue clear_value = {};

	clear_value.color.float32[0] = 0.6f;
	clear_value.color.float32[1] = 0.65f;
	clear_value.color.float32[2] = 0.4f;
	clear_value.color.float32[3] = 1.0f;


	VkRenderingAttachmentInfo color_attachment =
	{
		VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,	//VkStructureType          sType;
		VK_NULL_HANDLE,									//const void*              pNext;
		image_view,										//VkImageView              imageView;
		VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,		//VkImageLayout            imageLayout;
		VK_RESOLVE_MODE_NONE,							//VkResolveModeFlagBits    resolveMode;
		VK_NULL_HANDLE,									//VkImageView              resolveImageView;
		VK_IMAGE_LAYOUT_UNDEFINED,						//VkImageLayout            resolveImageLayout;
		VK_ATTACHMENT_LOAD_OP_CLEAR,					//VkAttachmentLoadOp       loadOp;
		VK_ATTACHMENT_STORE_OP_STORE,					//VkAttachmentStoreOp      storeOp;
		clear_value										//VkClearValue             clearValue;
	};


	VkRenderingInfo rendering_info =
	{
		VK_STRUCTURE_TYPE_RENDERING_INFO,	//VkStructureType                  sType;
		VK_NULL_HANDLE,						//const void*                      pNext;
		0,									//VkRenderingFlags                 flags;
		render_area,						//VkRect2D                         renderArea;
		1,									//uint32_t                         layerCount;
		0,									//uint32_t                         viewMask;
		1,									//uint32_t                         colorAttachmentCount;
		&color_attachment,					//const VkRenderingAttachmentInfo* pColorAttachments;
		VK_NULL_HANDLE,						//const VkRenderingAttachmentInfo* pDepthAttachment;
		VK_NULL_HANDLE						//const VkRenderingAttachmentInfo* pStencilAttachment;
	};

	vkCmdBeginRendering(command_buffer, &rendering_info);

}




bool device_wait_idle(const VkDevice &device)
{
	if (device == VK_NULL_HANDLE)
	{
		return false;
	}

	VkResult result = VK_SUCCESS;

	result = vkDeviceWaitIdle(device);
	if (result != VK_SUCCESS)
	{
		cout << "vkDeviceWaitIdle failed. " << result << endl;
		return false;
	}

	return true;
}




bool select_surface_format(VkFormat &format, vector<VkSurfaceFormatKHR> &surface_formats)
{
	for (const auto &i : surface_formats)
	{
		if (i.format == VK_FORMAT_B8G8R8A8_SRGB)
		{
			format = VK_FORMAT_B8G8R8A8_SRGB;
			return true;
		}
	}

	for (const auto &i : surface_formats)
	{
		if (i.format == VK_FORMAT_B8G8R8A8_UNORM)
		{
			format = VK_FORMAT_B8G8R8A8_UNORM;
			return true;
		}
	}

	return false;
}