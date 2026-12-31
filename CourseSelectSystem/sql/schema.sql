-- 选课系统数据库表结构（公共 DDL，三人共建）
-- 李增海主责汇总，高浩然/唐吴汗各补充自己业务表

CREATE TABLE IF NOT EXISTS students (
    id          SERIAL PRIMARY KEY,
    username    VARCHAR(32) UNIQUE NOT NULL,
    name        VARCHAR(64) NOT NULL,
    grade       INTEGER DEFAULT 1
);

CREATE TABLE IF NOT EXISTS teachers (
    id          SERIAL PRIMARY KEY,
    username    VARCHAR(32) UNIQUE NOT NULL,
    name        VARCHAR(64) NOT NULL,
    department  VARCHAR(64)
);

CREATE TABLE IF NOT EXISTS courses (
    id          SERIAL PRIMARY KEY,
    code        VARCHAR(32) UNIQUE NOT NULL,
    title       VARCHAR(128) NOT NULL,
    credits     INTEGER NOT NULL CHECK (credits > 0),
    capacity    INTEGER NOT NULL CHECK (capacity > 0)
);

-- 教学任务（排课，李增海）
CREATE TABLE IF NOT EXISTS teaching_tasks (
    id          SERIAL PRIMARY KEY,
    course_id   INTEGER NOT NULL REFERENCES courses(id),
    teacher_id  INTEGER NOT NULL REFERENCES teachers(id),
    semester    VARCHAR(32) NOT NULL,
    UNIQUE (course_id, teacher_id, semester)
);

-- 排课记录（排课，李增海）
CREATE TABLE IF NOT EXISTS schedules (
    id              SERIAL PRIMARY KEY,
    task_id         INTEGER NOT NULL REFERENCES teaching_tasks(id),
    day_of_week     INTEGER NOT NULL CHECK (day_of_week BETWEEN 1 AND 7),
    start_section   INTEGER NOT NULL CHECK (start_section BETWEEN 1 AND 12),
    end_section     INTEGER NOT NULL CHECK (end_section >= start_section AND end_section <= 12),
    room            VARCHAR(64) NOT NULL,
    UNIQUE (task_id, day_of_week, start_section)
);

-- 选课记录（学生修课，高浩然）
CREATE TABLE IF NOT EXISTS enrollments (
    id          SERIAL PRIMARY KEY,
    student_id  INTEGER NOT NULL REFERENCES students(id),
    task_id     INTEGER NOT NULL REFERENCES teaching_tasks(id),
    UNIQUE (student_id, task_id)
);

-- 成绩记录（评课，唐吴汗）
CREATE TABLE IF NOT EXISTS grades (
    id              SERIAL PRIMARY KEY,
    enrollment_id   INTEGER UNIQUE NOT NULL REFERENCES enrollments(id),
    score           NUMERIC(5,2) NOT NULL CHECK (score BETWEEN 0 AND 100),
    published       BOOLEAN NOT NULL DEFAULT FALSE
);

-- 成绩按教学任务查询/发布时经 enrollments.task_id 关联，补充索引（幂等）
CREATE INDEX IF NOT EXISTS idx_enrollments_task ON enrollments(task_id);
