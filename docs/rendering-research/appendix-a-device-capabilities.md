# Appendix A: device capabilities [verified]

Queried on the target machine on 2026-12-11 with a small C program against the Homebrew Vulkan loader (MoltenVK
1.4.2), calling `vkGetPhysicalDeviceFeatures2` / `Properties2` and `vkEnumerateDeviceExtensionProperties`. The game
itself creates a Vulkan 1.2 instance; its log reports API 1.2.357.

Decoding notes:

- Queue flags 0x7 = graphics | compute | transfer.
- Memory type flags:
  - 0x1 = device-local;
  - 0xf = device-local, host-visible, host-coherent, host-cached;
  - 0x11 = device-local, lazily-allocated (maps to Metal memoryless).
- The `format … optimal` lines are `VkFormatFeatureFlags` for optimal tiling. 0x8001dd83 includes sampled, storage,
  colour attachment, blend and linear filtering.
- Not printed by the program, and therefore unverified here: 64-bit buffer atomics, `shaderClipDistance`, D24S8
  support.

```text
device Apple M5 Pro api 1.3.357 driver 0x28a2
driver MoltenVK / 1.4.2, conformance 1.4.4.0
subgroup size 32 stages 0x32 ops 0x6ff quadAllStages 1
descIdx: maxUpdateAfterBindSampledImages 1000000 maxPerStageUAB samplers 500000, nonUniformSampledImageNative 1
limits: maxImage2D 32768, maxPerStageSampledImages 256, maxPerStageSamplers 16, maxBoundSets 8, maxPushConst 4096, maxColorAttachments 8, maxComputeShared 32768, maxComputeWG 1024 (1024,1024,1024), timestampPeriod 1.00, timestampComputeAndGraphics 1, sampleCounts color 0xf, maxSamplerAniso 16, maxDrawIndirectCount 1073741824, maxViewports 16
core: geometryShader 0 tessellationShader 1 multiDrawIndirect 1 drawIndirectFirstInstance 1 depthClamp 1 fillModeNonSolid 1 samplerAnisotropy 1 textureCompressionBC 1 ASTC 1 ETC2 1 shaderFloat64 0 shaderInt64 1 shaderInt16 1 pipelineStatisticsQuery 0 occlusionQueryPrecise 1 sparseBinding 0 shaderStorageImageWriteWithoutFormat 1 fragmentStoresAndAtomics 1 vertexPipelineStoresAndAtomics 1 independentBlend 1 dualSrcBlend 1 logicOp 0 depthBounds 1 wideLines 0
1.1: multiview 1 shaderDrawParameters 1 storageBuffer16BitAccess 1
1.2: descriptorIndexing 1 runtimeDescriptorArray 1 partiallyBound 1 updateAfterBindSampledImage 1 nonUniformSampledImageIdx 1 variableDescCount 1 bufferDeviceAddress 1 timelineSemaphore 1 drawIndirectCount 0 shaderFloat16 1 shaderInt8 1 samplerFilterMinmax 1 scalarBlockLayout 1 imagelessFramebuffer 1 hostQueryReset 1 vulkanMemoryModel 1 shaderSubgroupExtendedTypes 1 separateDepthStencilLayouts 1
1.3 (reported struct, device API may be lower): dynamicRendering 1 synchronization2 1 maintenance4 1 subgroupSizeControl 1 computeFullSubgroups 1 shaderDemoteToHelper 1 textureCompressionASTC_HDR 1
device extensions (131):
  VK_KHR_16bit_storage 1
  VK_KHR_8bit_storage 1
  VK_KHR_bind_memory2 1
  VK_KHR_buffer_device_address 1
  VK_KHR_calibrated_timestamps 1
  VK_KHR_copy_commands2 1
  VK_KHR_create_renderpass2 1
  VK_KHR_dedicated_allocation 3
  VK_KHR_deferred_host_operations 4
  VK_KHR_depth_stencil_resolve 1
  VK_KHR_descriptor_update_template 1
  VK_KHR_device_group 4
  VK_KHR_driver_properties 1
  VK_KHR_dynamic_rendering 1
  VK_KHR_dynamic_rendering_local_read 1
  VK_KHR_external_fence 1
  VK_KHR_external_memory 1
  VK_KHR_external_semaphore 1
  VK_KHR_format_feature_flags2 2
  VK_KHR_fragment_shader_barycentric 1
  VK_KHR_get_memory_requirements2 1
  VK_KHR_global_priority 1
  VK_KHR_image_format_list 1
  VK_KHR_imageless_framebuffer 1
  VK_KHR_incremental_present 2
  VK_KHR_index_type_uint8 1
  VK_KHR_line_rasterization 1
  VK_KHR_load_store_op_none 1
  VK_KHR_maintenance1 2
  VK_KHR_maintenance2 1
  VK_KHR_maintenance3 1
  VK_KHR_maintenance4 2
  VK_KHR_maintenance5 1
  VK_KHR_maintenance6 1
  VK_KHR_maintenance7 1
  VK_KHR_maintenance8 1
  VK_KHR_maintenance9 1
  VK_KHR_map_memory2 1
  VK_KHR_multiview 1
  VK_KHR_portability_subset 1
  VK_KHR_present_id 1
  VK_KHR_present_id2 1
  VK_KHR_present_wait 1
  VK_KHR_present_wait2 1
  VK_KHR_push_descriptor 2
  VK_KHR_relaxed_block_layout 1
  VK_KHR_robustness2 1
  VK_KHR_sampler_mirror_clamp_to_edge 3
  VK_KHR_sampler_ycbcr_conversion 14
  VK_KHR_separate_depth_stencil_layouts 1
  VK_KHR_shader_draw_parameters 1
  VK_KHR_shader_expect_assume 1
  VK_KHR_shader_float_controls 4
  VK_KHR_shader_float_controls2 1
  VK_KHR_shader_float16_int8 1
  VK_KHR_shader_fma 1
  VK_KHR_shader_integer_dot_product 1
  VK_KHR_shader_maximal_reconvergence 1
  VK_KHR_shader_non_semantic_info 1
  VK_KHR_shader_relaxed_extended_instruction 1
  VK_KHR_shader_subgroup_extended_types 1
  VK_KHR_shader_subgroup_rotate 2
  VK_KHR_shader_subgroup_uniform_control_flow 1
  VK_KHR_shader_terminate_invocation 1
  VK_KHR_spirv_1_4 1
  VK_KHR_storage_buffer_storage_class 1
  VK_KHR_swapchain 70
  VK_KHR_swapchain_maintenance1 1
  VK_KHR_swapchain_mutable_format 1
  VK_KHR_synchronization2 1
  VK_KHR_timeline_semaphore 2
  VK_KHR_uniform_buffer_standard_layout 1
  VK_KHR_variable_pointers 1
  VK_KHR_vertex_attribute_divisor 1
  VK_KHR_vulkan_memory_model 3
  VK_KHR_zero_initialize_workgroup_memory 1
  VK_EXT_4444_formats 1
  VK_EXT_buffer_device_address 2
  VK_EXT_calibrated_timestamps 2
  VK_EXT_debug_marker 4
  VK_EXT_depth_clip_control 1
  VK_EXT_descriptor_indexing 2
  VK_EXT_extended_dynamic_state 1
  VK_EXT_extended_dynamic_state2 1
  VK_EXT_extended_dynamic_state3 2
  VK_EXT_external_memory_host 1
  VK_EXT_external_memory_metal 1
  VK_EXT_fragment_shader_interlock 1
  VK_EXT_global_priority 2
  VK_EXT_global_priority_query 1
  VK_EXT_hdr_metadata 3
  VK_EXT_host_image_copy 1
  VK_EXT_host_query_reset 1
  VK_EXT_image_2d_view_of_3d 1
  VK_EXT_image_robustness 1
  VK_EXT_index_type_uint8 1
  VK_EXT_inline_uniform_block 1
  VK_EXT_line_rasterization 1
  VK_EXT_load_store_op_none 1
  VK_EXT_memory_budget 1
  VK_EXT_metal_objects 2
  VK_EXT_pipeline_creation_cache_control 3
  VK_EXT_pipeline_creation_feedback 1
  VK_EXT_pipeline_robustness 1
  VK_EXT_post_depth_coverage 1
  VK_EXT_private_data 1
  VK_EXT_robustness2 1
  VK_EXT_sample_locations 1
  VK_EXT_sampler_filter_minmax 2
  VK_EXT_scalar_block_layout 1
  VK_EXT_separate_stencil_usage 1
  VK_EXT_shader_atomic_float 1
  VK_EXT_shader_demote_to_helper_invocation 1
  VK_EXT_shader_stencil_export 1
  VK_EXT_shader_subgroup_ballot 1
  VK_EXT_shader_subgroup_vote 1
  VK_EXT_shader_viewport_index_layer 1
  VK_EXT_subgroup_size_control 2
  VK_EXT_swapchain_maintenance1 1
  VK_EXT_texel_buffer_alignment 1
  VK_EXT_texture_compression_astc_hdr 1
  VK_EXT_tooling_info 1
  VK_EXT_vertex_attribute_divisor 3
  VK_AMD_gpu_shader_half_float 2
  VK_AMD_negative_viewport_height 1
  VK_AMD_shader_image_load_store_lod 1
  VK_AMD_shader_trinary_minmax 1
  VK_GOOGLE_display_timing 1
  VK_IMG_format_pvrtc 1
  VK_INTEL_shader_integer_functions2 1
  VK_NV_fragment_shader_barycentric 1
queue family 0 flags 0x7 count 1 timestampBits 64
queue family 1 flags 0x7 count 1 timestampBits 64
queue family 2 flags 0x7 count 1 timestampBits 64
queue family 3 flags 0x7 count 1 timestampBits 64
heap 0 size 64.0 GB flags 0x1
memtype 0 heap 0 flags 0x1
memtype 1 heap 0 flags 0xf
memtype 2 heap 0 flags 0x11
format R11G11B10F optimal 0x8001dd83
format RGBA16F optimal 0x8001dd83
format R32F optimal 0x8001dd83
format D32F optimal 0x1de01
format RG32UI optimal 0x8001cc83
format A2B10G10R10 optimal 0x8001dd83
```
