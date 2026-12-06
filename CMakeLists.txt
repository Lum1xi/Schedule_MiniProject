cmake_minimum_required(VERSION 4.1)
project(Schedule_MiniProject)

set(CMAKE_CXX_STANDARD 14)

add_executable(Schedule_MiniProject
        main.cpp
        Classes/DataTime.h
        Classes/MonthType.h
        Classes/lesson.h
        Classes/lessonType.h
        Classes/Professor.h
        Classes/work_day.h)
