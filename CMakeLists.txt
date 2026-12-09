cmake_minimum_required(VERSION 4.1)
project(Schedule_MiniProject)

set(CMAKE_CXX_STANDARD 14)

add_executable(Schedule_MiniProject
        main.cpp
        Classes/DataTime.h
        Classes/DataTime.cpp
        Classes/MonthType.h
        Classes/lesson.h
        Classes/lesson.cpp
        Classes/lessonType.h
        Classes/Professor.h
        Classes/Professor.cpp
        Classes/work_day.h
        Classes/work_day.cpp
        Classes/work_week.h
        Classes/work_week.cpp
        Classes/WeekDayType.h
        Classes/binary_io.h
        Classes/schedule_file.h
        Classes/schedule_file.cpp)
