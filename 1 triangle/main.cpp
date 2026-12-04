#include"vulkan functions.h"
#include<iostream>

using namespace std;

#define FRAME_INCREMENT CURRENT_FRAME = (CURRENT_FRAME + 1) % FRAMES_IN_FLIGHT

const unsigned short FRAMES_IN_FLIGHT = 2;
	  unsigned short CURRENT_FRAME	  = 0;




struct Render
{
	Instance	 instance;
	Surface		 surface;
	Device		 device;
	Swapchain	 swapchain;
	Command_Pool main_command_pool;

	vector<Image_View> swapchain_image_views;
	vector<Semaphore>  frame_semaphores;		// Used with FRAMES_IN_FLIGHT.
	vector<Semaphore>  swapchain_semaphores;	// Used with swapchain images. 
	vector<Fence>	   frame_fences;			// Used with FRAMES_IN_FLIGHT.

	VkQueue graphics_queue = VK_NULL_HANDLE;

	uint32_t graphics_index = -1;

	vector<VkCommandBuffer>  main_command_buffers;		// Allocated from main command pool.
	vector<VkPhysicalDevice> physical_devices;		
	vector<VkPresentModeKHR> present_modes;	
	vector<VkImage>			 swapchain_images;	

	VkPresentModeKHR  present_mode   = VK_PRESENT_MODE_FIFO_KHR;
	VkFormat		  surface_format = {};
	VkExtent2D		  image_extent   = {};
		
};




bool setup			 (Library &, Window &, Render &);
bool create_pipelines(const VkExtent2D &, const VkFormat&, Pipeline_Layout &, Pipeline &);

bool draw		  (Render &, Pipeline &);
bool resize_window(Render &);
bool record		  (const VkCommandBuffer &,
				   const VkExtent2D		 &,
				   const VkImage		 &,
				   const VkImageView	 &,
				   const VkPipeline		 &,
				   const VkViewport		 &,
				   const VkRect2D		 &,
						 uint32_t,
						 uint32_t);




int main()
{
	Library library;
	Window  window(800, 600);
	Render  render;

	Pipeline_Layout pipeline_layout;
	Pipeline		graphics_pipeline;
	
	if (!setup(library, window, render)) return 0;

	if (!create_pipelines(render.image_extent, render.surface_format, pipeline_layout, graphics_pipeline)) return 0;
	
	

	while (message_loop(window.msg))
	{
		if (IsIconic(window.hwnd))
		{
			continue;
		}

		if (!draw(render, graphics_pipeline)) break;
	}

	device_wait_idle(vk::device);

	return 0;
}




bool setup(Library &library, Window &window, Render &render)
{
	//Create Instance.
	//----------------------------------------------------------------------------------------------------------------

	vector<const char*> instance_extensions = { VK_KHR_SURFACE_EXTENSION_NAME, VK_KHR_OS_EXTENSION_NAME };

	if (!global_commands		   (library.library))						return false;
	if (!create_instance		   (vk::instance, instance_extensions))		return false;
	if (!instance_commands		   (vk::instance, instance_extensions))		return false;
	if (!enumerate_physical_devices(vk::instance, render.physical_devices)) return false;


	//Create Surface.
	//----------------------------------------------------------------------------------------------------------------

	if (!create_surface(vk::instance, window, vk::surface)) return false;


	//Select Physical Device.
	//----------------------------------------------------------------------------------------------------------------

	vk::physical_device = render.physical_devices[1];


	//Queues.
	//----------------------------------------------------------------------------------------------------------------

	vector<VkQueueFamilyProperties2> queue_family_properties;

	if (!get_physical_device_queue_family_properties(vk::physical_device, queue_family_properties)) return false;

	size_t size = queue_family_properties.size();

	vector<bool> surface_support(size);
	vector<bool> present_support(size);
	vector<bool> queue_flags	(size);
	
	for (int i = 0; i < size; i++)
	{
		surface_support[i] = get_physical_device_surface_support_KHR(vk::physical_device, vk::surface, i);
	}

	for (int i = 0; i < size; i++)
	{
		present_support[i] = get_physical_device_presentation_support_KHR(vk::physical_device, i);
	}

	for (int i = 0; i < size; i++)
	{
		queue_flags[i] = check_queue(VK_QUEUE_GRAPHICS_BIT, queue_family_properties[i]);
	}

	
	// Select index queue family index that supports VK_QUEUE_GRAPHICS_BIT, presentation support, and surface support.
	//----------------------------------------------------------------------------------------------------------------

	for (int i = 0; i < size; i++)
	{
		if (surface_support[i] == true && present_support[i] == true && queue_flags[i] == true)
		{
			render.graphics_index = i;
			break;
		}
	}

	if (render.graphics_index == -1)
	{
		cout << "Queue Family Index does not support presentation, graphics queue, and surface" << endl;
		return false;
	}


	//Graphics Queue
	//--------------

	float graphics_priorities[] = { 1.0 };

	VkDeviceQueueCreateInfo graphics_queue_create_info =
	{
		VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,			//VkStructureType          sType;
		VK_NULL_HANDLE,										//const void*              pNext;
		0,													//VkDeviceQueueCreateFlags flags;
		render.graphics_index,								//uint32_t                 queueFamilyIndex;
		1,													//uint32_t                 queueCount;
		graphics_priorities									//const float*             pQueuePriorities;
	};


	vector<VkDeviceQueueCreateInfo> device_queue_create_infos = { graphics_queue_create_info };


	//Create Device.
	//----------------------------------------------------------------------------------------------------------------

	vector<const char*> device_extensions = { VK_KHR_SWAPCHAIN_EXTENSION_NAME , VK_KHR_SHADER_DRAW_PARAMETERS_EXTENSION_NAME };

	if (!create_device	 (vk::physical_device, device_queue_create_infos, device_extensions, vk::device)) return false;
	if (!device_commmands(vk::device, device_extensions))												  return false;


	//Get Queues.
	//----------------------------------------------------------------------------------------------------------------

	get_device_queue(vk::device, render.graphics_index, render.graphics_queue);


	//Create Swapchain.
	//----------------------------------------------------------------------------------------------------------------
	
	uint32_t min_image_count = 3;

	VkSurfaceCapabilitiesKHR   surface_capabilities_KHR = {};
	vector<VkSurfaceFormatKHR> surface_formats;

	if (!get_physical_device_surface_capabilities_KHR(vk::physical_device, vk::surface, surface_capabilities_KHR))
	{
		return false;
	}

	render.image_extent = surface_capabilities_KHR.currentExtent;

	if (!get_physical_device_surface_formats_KHR	 (vk::physical_device, vk::surface, surface_formats))	   return false;		
	if (!select_surface_format						 (render.surface_format, surface_formats))				   return false;
	if (!get_physical_device_surface_present_mode_KHR(vk::physical_device, vk::surface, render.present_modes)) return false;
	
	for (const auto &i : render.present_modes)
	{
		if (i == VK_PRESENT_MODE_MAILBOX_KHR)
		{
			render.present_mode = VK_PRESENT_MODE_MAILBOX_KHR;
		}
	}

	if (surface_capabilities_KHR.minImageCount > min_image_count || surface_capabilities_KHR.maxImageCount < min_image_count)
	{
		min_image_count = surface_capabilities_KHR.minImageCount;
	}

	if (!(surface_capabilities_KHR.supportedUsageFlags & VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT))
	{
		cout << "Swapchain does not support VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT." << endl;
		return false;
	}

	VkSwapchainCreateInfoKHR swapchain_create_info_KHR =
	{
		VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,			//VkStructureType               sType;
		VK_NULL_HANDLE,											//const void*                   pNext;
		0,														//VkSwapchainCreateFlagsKHR     flags;
		vk::surface,											//VkSurfaceKHR                  surface;
		min_image_count,										//uint32_t                      minImageCount;
		render.surface_format,									//VkFormat                      imageFormat;
		VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,						//VkColorSpaceKHR               imageColorSpace;
		render.image_extent,								    //VkExtent2D                    imageExtent;
		1,														//uint32_t                      imageArrayLayers;
		VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,					//VkImageUsageFlags             imageUsage;
		VK_SHARING_MODE_EXCLUSIVE,								//VkSharingMode                 imageSharingMode;
		0,														//uint32_t                      queueFamilyIndexCount;
		VK_NULL_HANDLE,											//const uint32_t*               pQueueFamilyIndices;
		VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,					//VkSurfaceTransformFlagBitsKHR preTransform;
		VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,						//VkCompositeAlphaFlagBitsKHR   compositeAlpha;
		render.present_mode,									//VkPresentModeKHR              presentMode;
		VK_TRUE,												//VkBool32                      clipped;
		VK_NULL_HANDLE											//VkSwapchainKHR                oldSwapchain;
	};

	if (!create_swapchain		 (vk::device, swapchain_create_info_KHR, render.swapchain.swapchain)) return false;
	if (!get_swapchain_images_KHR(vk::device, render.swapchain.swapchain, render.swapchain_images))	  return false;

	render.swapchain_image_views.resize(render.swapchain_images.size());


	//Create Image Views.
	//----------------------------------------------------------------------------------------------------------------

	for (int i = 0; i < render.swapchain_image_views.size(); i++)
	{
		if (!create_image_view(vk::device, render.swapchain_images[i], render.surface_format, render.swapchain_image_views[i].image_view))
		{
			return false;
		}
	}


	//Create Command Pools.
	//----------------------------------------------------------------------------------------------------------------

	VkCommandPoolCreateInfo command_pool_create_info =
	{
		VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,				//VkStructureType          sType;
		VK_NULL_HANDLE,											//const void*              pNext;
		VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,		//VkCommandPoolCreateFlags flags;
		render.graphics_index									//uint32_t                 queueFamilyIndex;
	};

	if (!create_command_pool(vk::device, command_pool_create_info, render.main_command_pool.command_pool)) return false;


	//Allocate Command Buffers.
	//----------------------------------------------------------------------------------------------------------------

	render.main_command_buffers.resize(FRAMES_IN_FLIGHT);

	VkCommandBufferAllocateInfo command_buffer_allocate_info =
	{
		VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,						//VkStructureType      sType;
		VK_NULL_HANDLE,														//const void*          pNext;
		render.main_command_pool.command_pool,								//VkCommandPool        commandPool;
		VK_COMMAND_BUFFER_LEVEL_PRIMARY,									//VkCommandBufferLevel level;
		static_cast<uint32_t>(render.main_command_buffers.size())			//uint32_t             commandBufferCount;
	};

	if (!allocate_command_buffers(vk::device, command_buffer_allocate_info, render.main_command_buffers)) return false;


	//Create Semaphores.
	//----------------------------------------------------------------------------------------------------------------

	render.frame_semaphores.resize    (FRAMES_IN_FLIGHT);
	render.swapchain_semaphores.resize(render.swapchain_images.size());

	for (auto &i : render.frame_semaphores)
	{
		if (!create_semaphore(vk::device, i.semaphore)) return false;
	}

	for (auto &i : render.swapchain_semaphores)
	{
		if (!create_semaphore(vk::device, i.semaphore)) return false;
	}


	//Create Fences.
	//----------------------------------------------------------------------------------------------------------------

	render.frame_fences.resize(FRAMES_IN_FLIGHT);

	for (auto& i : render.frame_fences)
	{
		if (!create_fence(vk::device, i.fence)) return false;
	}
	
	return true;
}




bool create_pipelines(const VkExtent2D		&image_extent, 
					  const VkFormat		&surface_format,
							Pipeline_Layout	&pipeline_layout, 
							Pipeline		&graphics_pipeline)
{
	//Create Shaders.
	//----------------------------------------------------------------------------------------------------------------

	/*
	Shader vertex("shaders/vert.spv");
	if (!vertex) return false;

	Shader fragment("shaders/frag.spv");
	if (!fragment) return false;
	*/

	Shader slang("shaders/slang.spv");
	if (!slang) return false;
	

	//Create Pipeline Layouts.
	//----------------------------------------------------------------------------------------------------------------

	if (!create_pipeline_layout(vk::device, pipeline_layout.pipeline_layout)) return false;

	VkViewport viewport =
	{
		0.0f,												//float x;
		0.0f,												//float y;
		static_cast<float>(image_extent.width),				//float width;
		static_cast<float>(image_extent.height),			//float height;
		0.0f,												//float minDepth;
		1.0f												//float maxDepth;
	};


	//Create Pipeline.
	//----------------------------------------------------------------------------------------------------------------

	VkPipelineShaderStageCreateInfo shader_vertex_stage =
	{
		VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,		//VkStructureType                  sType;
		VK_NULL_HANDLE,												//const void*                      pNext;
		0,															//VkPipelineShaderStageCreateFlags flags;
		VK_SHADER_STAGE_VERTEX_BIT,									//VkShaderStageFlagBits            stage;
		slang.shader,												//VkShaderModule                   module;
		"main",														//const char*                      pName;
		VK_NULL_HANDLE												//const VkSpecializationInfo*      pSpecializationInfo;
	};

	VkPipelineShaderStageCreateInfo shader_fragment_stage =
	{
		VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
		VK_NULL_HANDLE,
		0,
		VK_SHADER_STAGE_FRAGMENT_BIT,
		slang.shader,
		"main",
		VK_NULL_HANDLE
	};

	vector<VkPipelineShaderStageCreateInfo> shader_stages = { shader_vertex_stage, shader_fragment_stage };

	if (!create_graphics_pipeline(vk::device,
								      shader_stages,
								      VK_NULL_HANDLE,
								      viewport,
								      surface_format,
								      pipeline_layout.pipeline_layout,
								      graphics_pipeline.pipeline))
	{
		return false;
	}	

	return true;
}




bool draw(Render& render, Pipeline& graphics_pipeline)
{
	VkFence		    fence			  = render.frame_fences[CURRENT_FRAME].fence;
	VkSemaphore	    image_semaphore   = render.frame_semaphores[CURRENT_FRAME].semaphore;
	VkSemaphore	    present_semaphore = VK_NULL_HANDLE;
	VkImageView		image_view		  = VK_NULL_HANDLE;
	uint32_t		image_index		  = -1;

	if (render.swapchain.swapchain == VK_NULL_HANDLE)
	{
		if (!resize_window(render)) return false;
	}

	VkViewport viewport =
	{
		0.0f,												//float x;
		0.0f,												//float y;
		static_cast<float>(render.image_extent.width),		//float width;
		static_cast<float>(render.image_extent.height),		//float height;
		0.0f,												//float minDepth;
		1.0f												//float maxDepth;
	};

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

	if (!wait_for_fence(vk::device, fence)) return false;
	if (!reset_fence(vk::device, fence)) return false;

	if (!acquire_next_image_KHR(vk::device, render.swapchain.swapchain, image_semaphore, VK_NULL_HANDLE, image_index))
	{
		return false;
	}

	present_semaphore = render.swapchain_semaphores[image_index].semaphore;
	image_view		  = render.swapchain_image_views[image_index].image_view;


	if (!record(render.main_command_buffers[CURRENT_FRAME],
		render.image_extent,
		render.swapchain_images[image_index],
		image_view,
		graphics_pipeline.pipeline,
		viewport,
		scissor,
		render.graphics_index,
		image_index))
	{
		return false;
	}




	VkSemaphoreSubmitInfo wait_semaphore_submit_info =
	{
		VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,			//VkStructureType       sType;
		VK_NULL_HANDLE,										//const void*           pNext;
		image_semaphore,									//VkSemaphore           semaphore;
		0,													//uint64_t              value;		- ignored; not a timeline semaphore
		VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,    //VkPipelineStageFlags2 stageMask;
		0													//uint32_t              deviceIndex;
	};

	vector<VkSemaphoreSubmitInfo> wait_semaphore_submit_infos = { wait_semaphore_submit_info };




	VkCommandBufferSubmitInfo command_buffer_submit_info =
	{
		VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO,				 //VkStructureType sType;
		VK_NULL_HANDLE,												 //const void*     pNext;
		render.main_command_buffers[CURRENT_FRAME],					 //VkCommandBuffer commandBuffer;
		0															 //uint32_t        deviceMask;
	};

	vector<VkCommandBufferSubmitInfo> command_buffers_submit_infos = { command_buffer_submit_info };

	VkSemaphoreSubmitInfo signal_semaphore_submit_info =
	{
		VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,			//VkStructureType       sType;
		VK_NULL_HANDLE,										//const void*           pNext;
		present_semaphore,									//VkSemaphore           semaphore;
		0,													//uint64_t              value;		- ignored; not a timeline semaphore
		0,												    //VkPipelineStageFlags2 stageMask;
		0													//uint32_t              deviceIndex;
	};

	vector<VkSemaphoreSubmitInfo> signal_semaphore_submit_infos = { signal_semaphore_submit_info };




	VkSubmitInfo2 submit_info =
	{
		VK_STRUCTURE_TYPE_SUBMIT_INFO_2,								//VkStructureType                  sType;
		VK_NULL_HANDLE,													//const void*                      pNext;
		0,																//VkSubmitFlags                    flags;
		static_cast<uint32_t>(wait_semaphore_submit_infos.size()),		//uint32_t                         waitSemaphoreInfoCount;
		wait_semaphore_submit_infos.data(),								//const VkSemaphoreSubmitInfo*     pWaitSemaphoreInfos;
		static_cast<uint32_t>(command_buffers_submit_infos.size()),		//uint32_t                         commandBufferInfoCount;
		command_buffers_submit_infos.data(),							//const VkCommandBufferSubmitInfo* pCommandBufferInfos;
		static_cast<uint32_t>(signal_semaphore_submit_infos.size()),	//uint32_t                         signalSemaphoreInfoCount;
		signal_semaphore_submit_infos.data()							//const VkSemaphoreSubmitInfo*     pSignalSemaphoreInfos;
	};




	vector<VkSubmitInfo2> submit_infos = { submit_info };

	if (!queue_submit(render.graphics_queue, submit_infos, fence)) return false;


	VkPresentInfoKHR present_info_KHR =
	{
		VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,		//VkStructureType       sType;
		VK_NULL_HANDLE,							//const void*           pNext;
		1,										//uint32_t              waitSemaphoreCount;
		&present_semaphore,						//const VkSemaphore*    pWaitSemaphores;
		1,										//uint32_t              swapchainCount;
		&render.swapchain.swapchain,			//const VkSwapchainKHR* pSwapchains;
		&image_index,							//const uint32_t*       pImageIndices;
		VK_NULL_HANDLE,							//VkResult*             pResults;
	};




	VkResult result = vkQueuePresentKHR(render.graphics_queue, &present_info_KHR);

	if (result == VK_SUBOPTIMAL_KHR || result == VK_ERROR_OUT_OF_DATE_KHR)
	{
		// Window probably minimized.
		if (!resize_window(render)) return false;
		return true;
	}
	else if (result != VK_SUCCESS)
	{
		cout << "vkQueuePresentKHR failed: " << result << endl;
		return false;
	}


	FRAME_INCREMENT;

	return true;
}




bool resize_window(Render &render)
{
	device_wait_idle(vk::device);

	uint32_t	   min_image_count = static_cast<uint32_t>(render.swapchain_images.size());
	VkSwapchainKHR old_swapchain   = render.swapchain.swapchain;

	VkSurfaceCapabilitiesKHR surface_capabilities_KHR = {};




	// The swapchain probably got cleaned up when the window minimized
	render.swapchain_image_views.clear();

	if (!get_physical_device_surface_capabilities_KHR(vk::physical_device, vk::surface, surface_capabilities_KHR))
	{		
		return false;
	}

	render.image_extent = surface_capabilities_KHR.currentExtent;

	if (render.image_extent.height == 0 || render.image_extent.width == 0)
	{
		// The window is in a minimized state and it needs to be handled.
		return true;
	}

	VkSwapchainCreateInfoKHR swapchain_create_info_KHR =
	{
		VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,			//VkStructureType               sType;
		VK_NULL_HANDLE,											//const void*                   pNext;
		0,														//VkSwapchainCreateFlagsKHR     flags;
		vk::surface,											//VkSurfaceKHR                  surface;
		min_image_count,										//uint32_t                      minImageCount;
		render.surface_format,									//VkFormat                      imageFormat;
		VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,						//VkColorSpaceKHR               imageColorSpace;
		render.image_extent,								    //VkExtent2D                    imageExtent;
		1,														//uint32_t                      imageArrayLayers;
		VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,					//VkImageUsageFlags             imageUsage;
		VK_SHARING_MODE_EXCLUSIVE,								//VkSharingMode                 imageSharingMode;
		0,														//uint32_t                      queueFamilyIndexCount;
		VK_NULL_HANDLE,											//const uint32_t*               pQueueFamilyIndices;
		VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,					//VkSurfaceTransformFlagBitsKHR preTransform;
		VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,						//VkCompositeAlphaFlagBitsKHR   compositeAlpha;
		render.present_mode,									//VkPresentModeKHR              presentMode;
		VK_TRUE,												//VkBool32                      clipped;
		old_swapchain											//VkSwapchainKHR                oldSwapchain;
	};

	if (!create_swapchain		 (vk::device, swapchain_create_info_KHR, render.swapchain.swapchain)) return false;
	if (!get_swapchain_images_KHR(vk::device, render.swapchain.swapchain, render.swapchain_images))	  return false;

	//---------------------------------------------------------------------------------------------




	// Create Image Views.
	//---------------------------------------------------------------------------------------------

	render.swapchain_image_views.resize(render.swapchain_images.size());

	for (int i = 0; i < render.swapchain_image_views.size(); i++)
	{
		if (!create_image_view(vk::device, render.swapchain_images[i], render.surface_format, render.swapchain_image_views[i].image_view))
		{
			return false;
		}
	}

	//---------------------------------------------------------------------------------------------

	destroy_swapchain(vk::device, old_swapchain);

	return true;
}




bool record(const VkCommandBuffer &command_buffer,
			const VkExtent2D	  &image_extent,
			const VkImage		  &image,
			const VkImageView	  &image_view,
			const VkPipeline	  &pipeline,
			const VkViewport	  &viewport,
			const VkRect2D		  &scissor,
				  uint32_t         graphics_index,
				  uint32_t         image_index)
{
	if (!cmd_begin_command_buffer(command_buffer)) return false;

	VkImageMemoryBarrier2 image_memory_barrier =
	{
		VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,				//VkStructureType       sType;
		VK_NULL_HANDLE,											//const void*           pNext;
		VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT,						//VkPipelineStageFlags2 srcStageMask;
		VK_ACCESS_2_NONE,										//VkAccessFlags2        srcAccessMask;
		VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,		//VkPipelineStageFlags2 dstStageMask;
		VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,					//VkAccessFlags2        dstAccessMask;
		VK_IMAGE_LAYOUT_UNDEFINED,								//VkImageLayout         oldLayout;
		VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,				//VkImageLayout         newLayout;
		graphics_index,											//uint32_t              srcQueueFamilyIndex;
		graphics_index,											//uint32_t              dstQueueFamilyIndex;
		image,													//VkImage               image;

		{														//VkImageSubresourceRange subresourceRange;
			VK_IMAGE_ASPECT_COLOR_BIT,							//VkImageAspectFlags	  aspectMask;
			0,													//uint32_t				  baseMipLevel;
			1,													//uint32_t				  levelCount;
			0,													//uint32_t				  baseArrayLayer;
			1													//uint32_t				  layerCount;
		}
	};

	VkDependencyInfo dependency_info =
	{
		VK_STRUCTURE_TYPE_DEPENDENCY_INFO,		//VkStructureType              sType;
		VK_NULL_HANDLE,							//const void*                  pNext;
		0,										//VkDependencyFlags            dependencyFlags;
		0,										//uint32_t                     memoryBarrierCount;
		VK_NULL_HANDLE,							//const VkMemoryBarrier2*      pMemoryBarriers;
		0,										//uint32_t                     bufferMemoryBarrierCount;
		VK_NULL_HANDLE,							//const VkBufferMemoryBarrier2*pBufferMemoryBarriers;
		1,										//uint32_t                     imageMemoryBarrierCount;
		&image_memory_barrier,					//const VkImageMemoryBarrier2* pImageMemoryBarriers;
	};

	vkCmdPipelineBarrier2(command_buffer, &dependency_info);




	// vkCmdBeginRendering
	cmd_begin_rendering(command_buffer, image_extent, image_view);

	//-----------------------------------------------------------------------------------------------------------------------------

	vkCmdBindPipeline(command_buffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);

	vkCmdSetViewport(command_buffer, 0, 1, &viewport);
	vkCmdSetScissor(command_buffer, 0, 1, &scissor);

	vkCmdDraw(command_buffer, 3, 1, 0, 0);

	//-----------------------------------------------------------------------------------------------------------------------------

	vkCmdEndRendering(command_buffer);




	VkImageMemoryBarrier2 image_memory_barrier1 =
	{
		VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,				//VkStructureType       sType;
		VK_NULL_HANDLE,											//const void*           pNext;
		VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,		//VkPipelineStageFlags2 srcStageMask;
		VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,					//VkAccessFlags2        srcAccessMask;
		VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,		//VkPipelineStageFlags2 dstStageMask;
		VK_ACCESS_2_NONE,										//VkAccessFlags2        dstAccessMask;
		VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL ,				//VkImageLayout         oldLayout;
		VK_IMAGE_LAYOUT_PRESENT_SRC_KHR ,						//VkImageLayout         newLayout;
		graphics_index,											//uint32_t              srcQueueFamilyIndex;
		graphics_index,											//uint32_t              dstQueueFamilyIndex;
		image,												    //VkImage               image;

		{														//VkImageSubresourceRange subresourceRange;
			VK_IMAGE_ASPECT_COLOR_BIT,							//VkImageAspectFlags	  aspectMask;
			0,													//uint32_t				  baseMipLevel;
			1,													//uint32_t				  levelCount;
			0,													//uint32_t				  baseArrayLayer;
			1													//uint32_t				  layerCount;
		}
	};

	VkDependencyInfo dependency_info1 =
	{
		VK_STRUCTURE_TYPE_DEPENDENCY_INFO,		//VkStructureType               sType;
		VK_NULL_HANDLE,							//const void*                   pNext;
		0,										//VkDependencyFlags             dependencyFlags;
		0,										//uint32_t                      memoryBarrierCount;
		VK_NULL_HANDLE,							//const VkMemoryBarrier2*       pMemoryBarriers;
		0,										//uint32_t                      bufferMemoryBarrierCount;
		VK_NULL_HANDLE,							//const VkBufferMemoryBarrier2* pBufferMemoryBarriers;
		1,										//uint32_t                      imageMemoryBarrierCount;
		&image_memory_barrier1,					//const VkImageMemoryBarrier2*  pImageMemoryBarriers;
	};

	vkCmdPipelineBarrier2(command_buffer, &dependency_info1);




	if (!cmd_end_command_buffer(command_buffer)) return false;

	return true;
}