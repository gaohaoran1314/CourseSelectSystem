#pragma once

#include "common/Result.h"
#include "common/Types.h"
#include "data/ScheduleDataManager.h"
#include <string>

namespace css {

// 排课应用逻辑控制器：编排教学任务安排、调课、课表查询
// 负责人：李增海
class ScheduleController {
public:
    explicit ScheduleController(ScheduleDataManager& dm) : dm_(dm) {}

    Result<void> arrangeTask(Id taskId, TimeSlot slot, const std::string& room);
    Result<void> adjustSchedule(Id scheduleId, TimeSlot slot, const std::string& room);
    Result<std::string> listSchedule();

private:
    ScheduleDataManager& dm_;
};

} // namespace css
