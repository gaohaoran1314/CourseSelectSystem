# 选课系统 CourseSelectSystem

《软件工程综合实训 1》课程作品：基于 **C++17 + PostgreSQL** 的终端选课系统，严格按四层分层模型实现**学生修课、教学任务排课、课程成绩评定**三条业务闭环。

## 功能概览

| 业务模块 | 操作者 | 功能 |
|---|---|---|
| 学生修课（高浩然） | 学生 | 选课（重复 / 容量 / 学分上限 / 时间冲突四项校验）、退课（已发布成绩禁止退课）、查询已修课程与学分合计 |
| 排课管理（李增海） | 教学秘书 | 查看教学任务、安排教学任务（任务 / 教师 / 教室三类冲突校验）、调课、取消排课、查看课表 |
| 成绩评定（唐吴汗） | 教师 | 录入与重新评定成绩（0~100 校验）、按教学任务发布成绩、查询成绩单（绩点、等级、统计） |

## 架构

```
presentation（终端菜单 View）
      ↓
application（用例控制器 Controller）
      ↓                    ↓
domain（实体与业务规则）   data（代管者 + libpq + PostgreSQL）
```

- 表现层不包含任何 SQL、不引用 `data/`；领域层不包含 SQL 与 libpq；
- 应用逻辑层通过构造函数注入代管者引用，负责用例编排；
- 数据管理层采用**代管者模式**（`DataManagerBase` + 三个业务代管者），统一参数化 SQL、事务与实体映射；
- 各层统一返回 `Result<T>`（成功携带值 / 失败携带错误码与中文消息）。

详见 `doc/系统UML类图与架构说明.md`、`doc/系统边界与内部交互说明.md`。

## 快速开始

### 1. 准备数据库（PostgreSQL）

```bash
createdb course_select
psql -d course_select -f sql/schema.sql
psql -d course_select -f sql/seed.sql
```

连接参数默认 `127.0.0.1:5432`，用户/密码 `postgres/postgres`，数据库 `course_select`，可用环境变量 `PGHOST`、`PGPORT`、`PGUSER`、`PGPASSWORD`、`PGDATABASE` 覆盖。

### 2. 构建

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

依赖：支持 C++17 的编译器、CMake ≥ 3.16、libpq 开发包。

### 3. 安装并从系统应用菜单启动

```bash
cmake --install build
# 可执行文件 → /usr/local/bin/CourseSelectSystem
# 桌面菜单项 → /usr/local/share/applications/CourseSelectSystem.desktop
desktop-file-validate /usr/local/share/applications/CourseSelectSystem.desktop
```

安装后在系统应用菜单点击「选课系统」即可启动（`Terminal=true`），不通过 QtCreator 运行。

## 目录结构

```
CMakeLists.txt
src/
  main.cpp                 组合根：创建连接、代管者、控制器、视图并启动终端主循环
  common/                  Types、Result<T>、输入工具
  domain/                  User / Student / Teacher / Course / TeachingTask / Schedule / ScheduleRule / Enrollment / Grade / TimeSlot
  application/             EnrollmentController / ScheduleController / GradeController
  data/                    DbConnection / DataManagerBase / 三个业务代管者
  presentation/            TerminalApp / EnrollmentView / ScheduleView / GradeView
sql/
  schema.sql               7 张表：students、teachers、courses、teaching_tasks、schedules、enrollments、grades
  seed.sql                 初始演示数据
desktop/
  CourseSelectSystem.desktop
doc/                       需求、架构、UML、数据库、模块说明与测试记录（见下）
  uml/                     PlantUML 源文件
  images/                  渲染后的 UML / 状态模型 / 交互模型截图
选课系统作品展示/           作品展示幻灯片、录屏讲解稿与展示视频
```

## 文档索引（`doc/`）

| 文档 | 内容 |
|---|---|
| `需求说明与业务逻辑.md` | 三条业务的角色、业务流程与业务规则 |
| `系统UML类图与架构说明.md` | 分层架构图、总体类图、类与源码对应、一致性核对 |
| `系统边界与内部交互说明.md` | 系统边界、外部交互、内部协作、扩展与错误传播路径 |
| `状态模型与交互模型说明.md` | （选做）三个对象的状态模型与六个用例的时序图 |
| `数据库设计说明.md` | 表结构、约束、初始化数据、代管者模式与持久化验证 |
| `选课模块说明.md` | 学生修课模块四层结构、规则、接口、测试步骤 |
| `排课模块设计说明.md` / `排课模块UML类说明.md` / `排课模块测试用例与运行记录.md` | 排课模块设计、类图与测试记录 |
| `成绩评定模块说明.md` | 成绩评定模块结构、规则、接口与联调步骤 |

## 展示材料（`选课系统作品展示/`）

| 文件 | 内容 |
|---|---|
| `选课系统作品展示.pptx` | 15 页展示幻灯片：功能、四层架构、UML 类模型、状态/交互模型、关键技术与难点、部署、测试、分工与心得 |
| `录屏讲解稿与OBS录制清单.md` | 7 分钟口播稿、OBS 参数（720p/30fps，≤50MB）、按 seed 数据实测的终端演示输入与预期输出 |
| `选课系统作品展示.mp4` | 作品展示视频（720p/30fps，6 分 12 秒，约 13MB），覆盖部署与菜单启动、三大模块功能演示、关键技术、模型一致性与分工心得；画面为真实程序运行输出与幻灯片 |
| `assets/` | 幻灯片所用架构图、类图素材 |

> 视频按试卷要求使用 OBS Studio 录制，讲解稿中给出从系统应用菜单启动程序、三个模块演示步骤以及录后检查清单。

## 团队分工

| 成员 | 全栈负责业务 | 覆盖层次 |
|---|---|---|
| 高浩然 | 学生修课 | EnrollmentView / EnrollmentController / Student、Course、Enrollment / EnrollmentDataManager |
| 李增海 | 排课管理 | ScheduleView / ScheduleController / TeachingTask、Schedule、ScheduleRule、TimeSlot / ScheduleDataManager |
| 唐吴汗 | 成绩评定 | GradeView / GradeController / Grade / GradeDataManager |

数据库、配置、终端框架与文档由三人共建。

## 分支说明

| 分支 | 说明 |
|---|---|
| `dev` | 开发主分支，整合三人全部提交 |
| `release` | 发布分支，与最终 `dev` 一致 |
| `dev-ghr` / `dev-lzh` / `dev-twh` | 三位成员各自的开发分支，保留原始本地提交历史 |

## 演示数据（`seed.sql`）

3 名学生、2 名教师、3 门课程、3 个教学任务、2 条排课、9 条选课记录、0 条成绩记录。程序内选择「1 学生修课」→「3 查询已修课程」输入学生编号 `1`，可看到 3 门课程、10 学分。

> 测试结束后可执行 `psql -d course_select -c "DROP SCHEMA public CASCADE; CREATE SCHEMA public;"` 并重新导入 `schema.sql`、`seed.sql` 恢复初始状态。
