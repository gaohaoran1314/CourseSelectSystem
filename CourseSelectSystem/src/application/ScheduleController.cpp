#include "ScheduleController.h"

namespace css {

// TODO(李增海): 通过 dm_ 与 Schedule::conflictsWith 等规则编排排课与冲突校验
Result<void> ScheduleController::arrangeTask(Id /*taskId*/, TimeSlot /*slot*/,
                                             const std::string& /*room*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "arrangeTask 待实现");
}

Result<void> ScheduleController::adjustSchedule(Id /*scheduleId*/, TimeSlot /*slot*/,
                                                const std::string& /*room*/) {
    return Result<void>::fail(ErrorCode::NotImplemented, "adjustSchedule 待实现");
}

Result<std::string> ScheduleController::listSchedule() {
    return Result<std::string>::fail(ErrorCode::NotImplemented, "listSchedule 待实现");
}

} // namespace css
