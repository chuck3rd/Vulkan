#ifndef VULKAN_FUNCTIONS_H
#define VULKAN_FUNCTIONS_H

#include"vulkan common.h"

extern PFN_vkGetInstanceProcAddr vkGetInstanceProcAddr;

#define GLOBAL_COMMANDS(name) extern PFN_##name name;
#define INSTANCE_COMMANDS(name) extern PFN_##name name;
#define INSTANCE_EXTENSION_COMMANDS(name, extension) extern PFN_##name name;
#define DEVICE_COMMANDS(name) extern PFN_##name name;
#define DEVICE_EXTENSION_COMMANDS(name, extension) extern PFN_##name name;

#include"vulkan functions.inl"




using std::vector;
using std::cout;
using std::endl;
using std::string;
using std::ifstream;




bool global_commands  (const LIBRARY_TYPE &);
bool instance_commands(const VkInstance &, const vector<const char*> &);
bool device_commmands (const VkDevice &, const vector<const char*> &);




bool check_extension(const char*, const vector<VkExtensionProperties> &);
bool check_layer	(const char*, const vector<VkLayerProperties> &);
bool check_queue	(const VkQueueFlags &, const VkQueueFamilyProperties2 &);

bool enumerate_instance_extension_properties(vector<VkExtensionProperties> &);
bool enumerate_instance_layers_properties	(vector<VkLayerProperties> &);
bool enumerate_physical_devices				(const VkInstance &, vector<VkPhysicalDevice> &);
bool enumerate_device_extension_properties	(const VkPhysicalDevice &, vector<VkExtensionProperties> &);

bool get_physical_device_queue_family_properties (const VkPhysicalDevice &, vector<VkQueueFamilyProperties2> &);
bool get_physical_device_surface_formats_KHR	 (const VkPhysicalDevice &, const VkSurfaceKHR &, vector<VkSurfaceFormatKHR> &);
bool get_physical_device_surface_present_mode_KHR(const VkPhysicalDevice &, const VkSurfaceKHR &, vector<VkPresentModeKHR> &);
bool get_physical_device_surface_support_KHR	 (const VkPhysicalDevice &, const VkSurfaceKHR &, uint32_t);
bool get_physical_device_presentation_support_KHR(const VkPhysicalDevice &, const uint32_t &);

// Legacy
bool get_physical_device_surface_capabilities_KHR(const VkPhysicalDevice &,	const VkSurfaceKHR &, VkSurfaceCapabilitiesKHR &);

bool create_instance		 (VkInstance &, const vector<const char*> &);
void destroy_instance		 (VkInstance &);
bool create_device			 (const VkPhysicalDevice &,	const vector<VkDeviceQueueCreateInfo> &, const vector<const char*> &, VkDevice &);
void destroy_device			 (VkDevice &);
bool create_surface		     (const VkInstance &, const Window &, VkSurfaceKHR &);
void destroy_surface		 (const VkInstance &, VkSurfaceKHR &);
bool create_swapchain		 (const VkDevice &, const VkSwapchainCreateInfoKHR &, VkSwapchainKHR &);
void destroy_swapchain		 (const VkDevice &, VkSwapchainKHR &);
bool create_command_pool	 (const VkDevice &, const VkCommandPoolCreateInfo &, VkCommandPool &);
void destroy_command_pool	 (const VkDevice &, VkCommandPool &);
bool create_semaphore		 (const VkDevice &, VkSemaphore &);
void destroy_semaphore		 (const VkDevice &, VkSemaphore &);
bool create_fence			 (const VkDevice &, VkFence &);
void destroy_fence			 (const VkDevice &, VkFence &);
bool create_shader_module	 (const VkDevice &, VkShaderModule &, const char*);
void destroy_shader_module	 (const VkDevice &, VkShaderModule &);
bool create_pipeline_layout  (const VkDevice &, VkPipelineLayout &);			//needs more work	
void destroy_pipeline_layout (const VkDevice &, VkPipelineLayout &);
bool create_graphics_pipeline(const VkDevice								  &,	//needs more work
							  const vector<VkPipelineShaderStageCreateInfo>   &,
							  const vector<VkVertexInputBindingDescription>   &,
							  const vector<VkVertexInputAttributeDescription> &,
							  const VkPipelineCache							  &,
							  const VkViewport								  &,
							  const VkFormat								  &,
							  const VkPipelineLayout						  &,
									VkPipeline								  &);
void destroy_pipeline		 (const VkDevice &, VkPipeline &);
bool create_image_view		 (const VkDevice &, const VkImage &, const VkFormat &, VkImageView &);	// needs more work
void destroy_image_view		 (const VkDevice &, VkImageView &);
bool create_buffer			 (const VkDevice &, const VkDeviceSize &, const VkBufferUsageFlags &,VkBuffer &);
void destroy_buffer			 (const VkDevice &, VkBuffer &);

bool allocate_command_buffers(const VkDevice &, const VkCommandBufferAllocateInfo &, vector<VkCommandBuffer> &);
void free_command_buffers	 (const VkDevice &, const VkCommandPool &, vector<VkCommandBuffer> &);					//Not used
bool allocate_memory		 (const VkDevice &, const VkBuffer &, const VkMemoryPropertyFlags&, VkDeviceMemory &);
void free_memory			 (const VkDevice &, VkDeviceMemory &);

bool bind_buffer_memory(const VkDevice &, const VkBuffer &, const VkDeviceMemory &);

bool get_instance_version	 (uint32_t &);
void get_device_queue		 (const VkDevice &, const uint32_t &, VkQueue &);
bool get_swapchain_images_KHR(const VkDevice &, const VkSwapchainKHR &, vector<VkImage> &);

bool acquire_next_image_KHR(const VkDevice &,
							const VkSwapchainKHR &,
							const VkSemaphore &,
							const VkFence &,
							uint32_t &);

bool queue_submit	  (const VkQueue &, const vector<VkSubmitInfo2> &, const VkFence &);
bool queue_present_KHR(const VkQueue &, const VkPresentInfoKHR &);
bool queue_wait_idle  (const VkQueue &);

bool wait_for_fence (const VkDevice &, const VkFence &);
bool wait_for_fences(const VkDevice &, const vector<VkFence> &);
bool wait_semaphores(const VkDevice &, const vector<VkSemaphore> &);

bool reset_fence(const VkDevice &, const VkFence &);

bool cmd_begin_command_buffer(const VkCommandBuffer &);
bool cmd_end_command_buffer	 (const VkCommandBuffer &);
void cmd_begin_rendering	 (const VkCommandBuffer &, const VkExtent2D &, const VkImageView &);  //needs to be changed
//void cmd_end_rendering		 (const VkCommandBuffer &);   not needed

bool device_wait_idle(const VkDevice &);

bool select_surface_format(VkFormat &, vector<VkSurfaceFormatKHR> &);
void destroy_instance	  (VkInstance &);

#endif // !VULKAN_FUNCTIONS_H