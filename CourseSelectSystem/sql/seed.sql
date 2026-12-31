-- 初始测试数据（供联调使用，三人共建）

INSERT INTO students (username, name, grade) VALUES
    ('s2025001', '高浩然', 2025),
    ('s2025002', '李增海', 2025),
    ('s2025003', '唐吴汗', 2025)
ON CONFLICT (username) DO NOTHING;

INSERT INTO teachers (username, name, department) VALUES
    ('t001', '王老师', '计算机学院'),
    ('t002', '李老师', '软件学院')
ON CONFLICT (username) DO NOTHING;

INSERT INTO courses (code, title, credits, capacity) VALUES
    ('CS101', 'C++ 程序设计', 4, 60),
    ('SE201', '软件工程', 3, 50),
    ('DB202', '数据库原理', 3, 50)
ON CONFLICT (code) DO NOTHING;

INSERT INTO teaching_tasks (course_id, teacher_id, semester) VALUES
    (1, 1, '2026-2027-1'),
    (2, 2, '2026-2027-1'),
    (3, 1, '2026-2027-1')
ON CONFLICT DO NOTHING;

INSERT INTO schedules (task_id, day_of_week, start_section, end_section, room) VALUES
    (1, 1, 1, 2, 'A101'),
    (2, 3, 3, 4, 'B202')
ON CONFLICT DO NOTHING;

-- 成绩模块联调数据（唐吴汗）：为 2026-2027-1 学期教学任务生成选课记录，幂等可重复执行
INSERT INTO enrollments (student_id, task_id)
SELECT s.id, t.id
FROM students s
CROSS JOIN teaching_tasks t
WHERE t.semester = '2026-2027-1'
ON CONFLICT (student_id, task_id) DO NOTHING;
