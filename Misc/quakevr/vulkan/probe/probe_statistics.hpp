// probe_statistics.hpp -- what the driver's compiler says about a pipeline (VK_KHR_pipeline_executable_properties):
// instructions, registers and so on, under the driver's own names. The pipeline must have been made with
// VK_PIPELINE_CREATE_CAPTURE_STATISTICS_BIT_KHR, and the feature pipelineExecutableInfo be on.

#pragma once

#include "probe_base.hpp"


namespace probe
{
struct Statistic
{
    std::string name;
    double      value = 0.0;
};

/// One compiled program of a pipeline: usually a stage, but a driver may merge or split them.
struct Executable
{
    std::string            name;
    VkShaderStageFlags     stages       = 0;
    uint32_t               subgroupSize = 0;
    std::vector<Statistic> statistics;

    /// The first statistic whose name contains `part`; `fallback` when there is none.
    [[nodiscard]] double value(std::string_view part, double fallback = -1.0) const
    {
        for (const Statistic& statistic : statistics)
        {
            if (statistic.name.find(part) != std::string::npos)
            {
                return statistic.value;
            }
        }

        return fallback;
    }

    /// "name value; name value; ..."
    [[nodiscard]] std::string text() const
    {
        std::string out;

        for (const Statistic& statistic : statistics)
        {
            out += textOf("%s%s %g", out.empty() ? "" : "; ", statistic.name.c_str(), statistic.value);
        }

        return out;
    }
};

[[nodiscard]] inline std::vector<Executable> executablesOf(const Base& base, VkPipeline pipeline)
{
    const VkPipelineInfoKHR which{.sType = VK_STRUCTURE_TYPE_PIPELINE_INFO_KHR, .pipeline = pipeline};
    uint32_t                count = 0;
    PROBE_VK(vkGetPipelineExecutablePropertiesKHR(base.device, &which, &count, nullptr));
    std::vector<VkPipelineExecutablePropertiesKHR> properties(count);

    for (VkPipelineExecutablePropertiesKHR& one : properties)
    {
        one = {.sType = VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_PROPERTIES_KHR};
    }

    PROBE_VK(vkGetPipelineExecutablePropertiesKHR(base.device, &which, &count, properties.data()));
    std::vector<Executable> out;

    for (uint32_t i = 0; i < count; ++i)
    {
        Executable& executable  = out.emplace_back();
        executable.name         = properties[i].name;
        executable.stages       = properties[i].stages;
        executable.subgroupSize = properties[i].subgroupSize;

        const VkPipelineExecutableInfoKHR info{.sType           = VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_INFO_KHR,
                                               .pipeline        = pipeline,
                                               .executableIndex = i};
        uint32_t                          number = 0;
        PROBE_VK(vkGetPipelineExecutableStatisticsKHR(base.device, &info, &number, nullptr));
        std::vector<VkPipelineExecutableStatisticKHR> list(number);

        for (VkPipelineExecutableStatisticKHR& one : list)
        {
            one = {.sType = VK_STRUCTURE_TYPE_PIPELINE_EXECUTABLE_STATISTIC_KHR};
        }

        PROBE_VK(vkGetPipelineExecutableStatisticsKHR(base.device, &info, &number, list.data()));

        for (const VkPipelineExecutableStatisticKHR& one : list)
        {
            const double value = one.format == VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_BOOL32_KHR ? (one.value.b32 != 0u ? 1.0 : 0.0)
                                 : one.format == VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_INT64_KHR
                                     ? static_cast<double>(one.value.i64)
                                 : one.format == VK_PIPELINE_EXECUTABLE_STATISTIC_FORMAT_UINT64_KHR
                                     ? static_cast<double>(one.value.u64)
                                     : one.value.f64;
            executable.statistics.push_back({one.name, value});
        }
    }

    return out;
}
} // namespace probe
