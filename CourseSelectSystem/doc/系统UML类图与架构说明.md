# 系统 UML 类图与分层架构说明

本文给出整个选课系统的分层架构图与领域/分层类图，与源码目录一一对应。各图的 PlantUML 源文件存放在 `doc/uml/`，渲染后的截图存放在 `doc/images/`：
- 分层架构图：`doc/images/uml_architecture.png`（源：`doc/uml/uml_architecture.puml`）
- 总体类图：`doc/images/uml_class_diagram.png`（源：`doc/uml/uml_class_diagram.puml`）
- 状态模型与交互模型（选做）：见《状态模型与交互模型说明》（`doc/状态模型与交互模型说明.md`）

各业务模块的细化类图另见：
- 排课模块：`doc/排课模块UML类说明.md`
- 成绩模块：`doc/成绩评定模块说明.md`
- 选课模块：`doc/选课模块说明.md`

## 1. 分层架构图

![分层架构图](images/uml_architecture.png)

```plantuml
@startuml
skinparam componentStyle rectangle
top to bottom direction

package "表现层 presentation" {
  [TerminalApp]
  [EnrollmentView]
  [ScheduleView]
  [GradeView]
}

package "应用逻辑层 application" {
  [EnrollmentController]
  [ScheduleController]
  [GradeController]
}

package "领域层 domain" {
  [User / Student / Teacher]
  [Course / TeachingTask]
  [Schedule / ScheduleRule]
  [Enrollment]
  [Grade]
  [TimeSlot]
}

package "数据管理层 data" {
  [DataManagerBase]
  [EnrollmentDataManager]
  [ScheduleDataManager]
  [GradeDataManager]
  [DbConnection]
}

database "PostgreSQL\ncourse_select" as PG

[TerminalApp] --> [EnrollmentView]
[TerminalApp] --> [ScheduleView]
[TerminalApp] --> [GradeView]

[EnrollmentView] --> [EnrollmentController]
[ScheduleView] --> [ScheduleController]
[GradeView] --> [GradeController]

[EnrollmentController] --> [EnrollmentDataManager]
[ScheduleController] --> [ScheduleDataManager]
[GradeController] --> [GradeDataManager]

[EnrollmentController] ..> [User / Student / Teacher]
[EnrollmentController] ..> [Course / TeachingTask]
[EnrollmentController] ..> [Enrollment]
[ScheduleController] ..> [Schedule / ScheduleRule]
[ScheduleController] ..> [TimeSlot]
[GradeController] ..> [Grade]

[EnrollmentDataManager] --|> [DataManagerBase]
[ScheduleDataManager] --|> [DataManagerBase]
[GradeDataManager] --|> [DataManagerBase]
[DataManagerBase] --> [DbConnection]
[DbConnection] --> PG : libpq
@enduml
```

## 2. 总体类图（含实体、控制器、代管者）

![总体类图](images/uml_class_diagram.png)

```plantuml
@startuml
skinparam classAttributeIconSize 0

package "common 公共层" {
  class Result<T> {
    +isOk() : bool
    +code() : ErrorCode
    +message() : string
    +value() : T
    +{static} ok(v) : Result<T>
    +{static} fail(code, msg) : Result<T>
  }
  class TimeSlot {
    +dayOfWeek : int
    +startSection : int
    +endSection : int
    +overlaps(other) : bool
    +isValid() : bool
    +toString() : string
  }
}

package "domain 领域层" {
  class User {
    #id : Id
    #username : string
    #name : string
    #role : Role
  }
  class Student {
    +kMaxSemesterCredits = 20
    +grade : int
    +canAddCredits(current, adding) : bool
    +{static} hasTimeConflict(candidate, existing) : bool
  }
  class Teacher {
    +department : string
  }
  class Course {
    +id : Id
    +code : string
    +title : string
    +credits : int
    +capacity : int
    +isFull(enrolledCount) : bool
    +remainingCapacity(enrolledCount) : int
  }
  class TeachingTask {
    +id : Id
    +courseId : Id
    +teacherId : Id
    +semester : string
  }
  class Schedule {
    +id : Id
    +taskId : Id
    +slot : TimeSlot
    +room : string
    +conflictsWith(other) : bool
  }
  class ScheduleRule {
    +{static} isValidRoom(room) : bool
    +{static} teacherConflict(...) : bool
    +{static} roomConflict(...) : bool
    +{static} taskConflict(...) : bool
  }
  class Enrollment {
    +id() : Id
    +studentId() : Id
    +taskId() : Id
    +belongsTo(studentId) : bool
    +isForTask(taskId) : bool
  }
  class Grade {
    +id : Id
    +enrollmentId : Id
    +score : double
    +published : bool
    +{static} validateScore(score) : Result<void>
    +{static} create(id, enrollmentId, score) : Result<Grade>
    +updateScore(newScore) : Result<void>
    +publish() : Result<void>
    +gradePoint() : double
    +gradeLevel() : string
    +isPassed() : bool
  }
}

package "application 应用逻辑层" {
  class EnrollmentController {
    -dm_ : EnrollmentDataManager&
    +selectCourse(studentId, taskId) : Result<void>
    +dropCourse(studentId, taskId) : Result<void>
    +listMyCourses(studentId) : Result<string>
  }
  class ScheduleController {
    -dm_ : ScheduleDataManager&
    +listTasks() : Result<string>
    +arrangeTask(taskId, slot, room) : Result<void>
    +adjustSchedule(scheduleId, slot, room) : Result<void>
    +cancelSchedule(scheduleId) : Result<void>
    +listSchedule() : Result<string>
  }
  class GradeController {
    -dm_ : GradeDataManager&
    +inputGrade(enrollmentId, score) : Result<void>
    +publishGrades(taskId) : Result<void>
    +queryGrades(taskId) : Result<string>
  }
}

package "data 数据管理层" {
  class DataManagerBase {
    #connection_ : DbConnectionPtr
    +execute(sql, params) : Result<int>
    +query(sql, params) : Result<PgResultPtr>
    +beginTransaction() : Result<void>
    +commitTransaction() : Result<void>
    +rollbackTransaction() : Result<void>
  }
  class EnrollmentDataManager {
    +findByStudent(studentId) : Result<vector<Enrollment>>
    +findByTask(taskId) : Result<vector<Enrollment>>
    +findScheduleSlotsByStudent(studentId) : Result<vector<TimeSlot>>
    +findScheduleSlotsByTask(taskId) : Result<vector<TimeSlot>>
    +findEnrolledCourses(studentId) : Result<vector<EnrolledCourseInfo>>
    +findStudentById(id) : Result<Student>
    +findCourseById(id) : Result<Course>
    +findTaskById(id) : Result<TeachingTask>
    +hasPublishedGrade(studentId, taskId) : Result<bool>
    +insert(e) : Result<void>
    +remove(studentId, taskId) : Result<void>
    +countByTask(taskId) : Result<int>
  }
  class ScheduleDataManager {
    +listTasks() : Result<vector<TeachingTask>>
    +listTaskInfos() : Result<vector<TaskInfo>>
    +listScheduleRows() : Result<vector<ScheduleRow>>
    +listSchedules() : Result<vector<Schedule>>
    +listSchedulesByTask(taskId) : Result<vector<Schedule>>
    +findScheduleById(id) : Result<Schedule>
    +findTeacherIdByTask(taskId) : Result<Id>
    +insertSchedule(s) : Result<void>
    +updateSchedule(s) : Result<void>
    +deleteSchedule(id) : Result<void>
  }
  class GradeDataManager {
    +enrollmentExists(enrollmentId) : Result<bool>
    +findByEnrollment(enrollmentId) : Result<optional<Grade>>
    +upsert(g) : Result<void>
    +findByTask(taskId) : Result<vector<Grade>>
    +findDetailsByTask(taskId) : Result<vector<GradeDetail>>
    +publishByTask(taskId) : Result<void>
  }
  class DbConnection {
    +connect() : bool
    +isConnected() : bool
    +handle() : PGconn*
    +lastError() : string
  }
}

package "presentation 表现层" {
  class TerminalApp {
    +registerModule(name, items)
    +run() : int
  }
  class EnrollmentView {
    +menuItems() : vector<MenuItem>
  }
  class ScheduleView {
    +menuItems() : vector<MenuItem>
  }
  class GradeView {
    +menuItems() : vector<MenuItem>
  }
}

' 继承关系
User <|-- Student
User <|-- Teacher

' 组合与依赖
Schedule *-- TimeSlot
Schedule ..> ScheduleRule
EnrollmentController ..> Student
EnrollmentController ..> Course
EnrollmentController ..> Enrollment

' 层间调用
TerminalApp o-- EnrollmentView
TerminalApp o-- ScheduleView
TerminalApp o-- GradeView

EnrollmentView --> EnrollmentController
ScheduleView --> ScheduleController
GradeView --> GradeController

EnrollmentController --> EnrollmentDataManager
ScheduleController --> ScheduleDataManager
GradeController --> GradeDataManager

EnrollmentDataManager --|> DataManagerBase
ScheduleDataManager --|> DataManagerBase
GradeDataManager --|> DataManagerBase
DataManagerBase o-- DbConnection

EnrollmentDataManager ..> Enrollment : 映射
EnrollmentDataManager ..> Course : 映射
EnrollmentDataManager ..> TeachingTask : 映射
ScheduleDataManager ..> Schedule : 映射
ScheduleDataManager ..> TeachingTask : 映射
GradeDataManager ..> Grade : 映射
@enduml
```

## 3. 类与源码文件对应表

| 类/类型 | 文件 |
|---|---|
| `TerminalApp`、`MenuItem` | `src/presentation/TerminalApp.{h,cpp}` |
| `EnrollmentView` | `src/presentation/EnrollmentView.{h,cpp}` |
| `ScheduleView` | `src/presentation/ScheduleView.{h,cpp}` |
| `GradeView` | `src/presentation/GradeView.{h,cpp}` |
| `EnrollmentController` | `src/application/EnrollmentController.{h,cpp}` |
| `ScheduleController` | `src/application/ScheduleController.{h,cpp}` |
| `GradeController` | `src/application/GradeController.{h,cpp}` |
| `User` | `src/domain/User.h` |
| `Student` | `src/domain/Student.h` |
| `Teacher` | `src/domain/Teacher.h` |
| `Course` | `src/domain/Course.h` |
| `TeachingTask` | `src/domain/TeachingTask.h` |
| `Schedule`、`ScheduleRule` | `src/domain/Schedule.h` |
| `Enrollment` | `src/domain/Enrollment.h` |
| `Grade` | `src/domain/Grade.h` |
| `DbConnection` | `src/data/DbConnection.{h,cpp}` |
| `DataManagerBase` | `src/data/DataManagerBase.{h,cpp}` |
| `EnrollmentDataManager`、`EnrolledCourseInfo` | `src/data/EnrollmentDataManager.{h,cpp}` |
| `ScheduleDataManager`、`TaskInfo`、`ScheduleRow` | `src/data/ScheduleDataManager.{h,cpp}` |
| `GradeDataManager`、`GradeDetail` | `src/data/GradeDataManager.{h,cpp}` |
| `Result<T>`、`ErrorCode`、`Role`、`Id` | `src/common/Result.h`、`Types.h` |
| `TimeSlot`、输入校验工具 | `src/common/Types.h`、`Utils.{h,cpp}` |

## 4. 与文档和实现的一致性核对

| 文档描述 | 代码对应 | 核对结果 |
|---|---|---|
| 表现层不访问数据库 | `src/presentation` 中无 `DbConnection`/`DataManager` 引用 | 一致 |
| 领域层不含 SQL | `src/domain` 中无 libpq、SQL 关键字 | 一致 |
| 应用逻辑层经代管者访问数据 | 控制器只持有对应 `XxxDataManager&`，调用其实体/查询方法 | 一致 |
| 代管者继承公共基类 | 三个代管者均 `public DataManagerBase` | 一致 |
| 选课四项校验 | `EnrollmentController::selectCourse` 重复/容量/学分/时间冲突 | 一致 |
| 退课限制 | `dropCourse` 校验存在性与 `hasPublishedGrade` | 一致 |
| 排课三类冲突 | `ScheduleRule::teacherConflict/roomConflict/taskConflict` | 一致 |
| 成绩规则 | `Grade::validateScore/create/updateScore/publish/gradePoint` | 一致 |
| 未发布成绩随退课清理 | `EnrollmentDataManager::remove` 事务内先删 `published = FALSE` 成绩再删选课记录 | 一致 |
| 数据表 7 张 | `sql/schema.sql`：students、teachers、courses、teaching_tasks、schedules、enrollments、grades | 一致 |

> 说明：UML 中只列关键公共方法与字段，构造函数、getter 与私有辅助方法以源码为准；截图已渲染至 `doc/images/`，PlantUML 源文件在 `doc/uml/`，可按《状态模型与交互模型说明》第 5 节的命令重新生成。
