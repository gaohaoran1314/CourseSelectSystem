# 排课模块 UML 类说明

负责人：李增海

下面的类图对应排课部分的代码结构，已渲染为截图 `doc/images/uml_schedule.png`（PlantUML 源文件：`doc/uml/uml_schedule.puml`）。

![排课模块UML类图](images/uml_schedule.png)

```plantuml
@startuml
skinparam classAttributeIconSize 0

package "表现层" {
  class ScheduleView {
    +menuItems() : vector<MenuItem>
    -onArrangeTask()
    -onAdjustSchedule()
    -onCancelSchedule()
    -onListSchedule()
  }
}

package "应用逻辑层" {
  class ScheduleController {
    +listTasks() : Result<string>
    +arrangeTask(taskId, slot, room) : Result<void>
    +adjustSchedule(scheduleId, slot, room) : Result<void>
    +cancelSchedule(scheduleId) : Result<void>
    +listSchedule() : Result<string>
    -checkAndSave(taskId, slot, room, excludeId) : Result<void>
  }
}

package "领域层" {
  class TimeSlot {
    +dayOfWeek : int
    +startSection : int
    +endSection : int
    +overlaps(other) : bool
    +isValid() : bool
    +toString() : string
  }
  class TeachingTask {
    +id() : Id
    +courseId() : Id
    +teacherId() : Id
    +semester() : string
  }
  class Schedule {
    +id() : Id
    +taskId() : Id
    +slot() : TimeSlot
    +room() : string
    +conflictsWith(other) : bool
  }
  class ScheduleRule {
    +{static} isValidRoom(room) : bool
    +{static} teacherConflict(...) : bool
    +{static} roomConflict(...) : bool
    +{static} taskConflict(...) : bool
  }
}

package "数据管理层" {
  class DataManagerBase {
    #connection_ : DbConnectionPtr
    +execute(sql, params) : Result<int>
    +query(sql, params) : Result<PgResultPtr>
    +beginTransaction() : Result<void>
    +commitTransaction() : Result<void>
    +rollbackTransaction() : Result<void>
  }
  class ScheduleDataManager {
    +listTasks() : Result<vector<TeachingTask>>
    +listTaskInfos() : Result<vector<TaskInfo>>
    +listScheduleRows() : Result<vector<ScheduleRow>>
    +listSchedules() : Result<vector<Schedule>>
    +listSchedulesByTask(taskId) : Result<vector<Schedule>>
    +findScheduleById(id) : Result<Schedule>
    +findTeacherIdByTask(taskId) : Result<Id>
    +insertSchedule(schedule) : Result<void>
    +updateSchedule(schedule) : Result<void>
    +deleteSchedule(id) : Result<void>
  }
}

ScheduleView --> ScheduleController : 调用
ScheduleController --> ScheduleDataManager : 读写
ScheduleDataManager --|> DataManagerBase : 继承
ScheduleDataManager ..> Schedule : 映射
ScheduleDataManager ..> TeachingTask : 映射
ScheduleController ..> ScheduleRule : 冲突判定
ScheduleController ..> Schedule : 组装
Schedule *-- TimeSlot : 包含
@enduml
```

## 类之间的关系说明

- ScheduleView 持有 ScheduleController 引用，菜单回调只调用控制器方法；
- ScheduleController 持有 ScheduleDataManager 引用，负责事务范围和冲突校验的顺序；
- ScheduleDataManager 继承 DataManagerBase，复用连接、参数化查询和事务方法，只处理 teaching_tasks、schedules 两张表；
- Schedule 组合 TimeSlot，ScheduleRule 是无状态规则类，集中放教师、教室、任务三类冲突判定；
- TaskInfo 和 ScheduleRow 是查询结果的展示结构，由代管者关联 courses、teachers 表后返回给控制器，不代表领域实体。
