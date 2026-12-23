add_library(kernel STATIC
    src/scheduling/sched.c
    src/scheduling/dispatcher.c

    src/tasks/task.c
    src/tasks/task_manager.c

    src/ipc/message_queue.c

    src/sync/delay.c
    src/sync/mutex.c
    src/sync/semaphore.c
    src/sync/timer.c
)

target_include_directories(kernel PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

target_link_libraries(kernel PRIVATE
    stm32_hal
    segger_rtt
    segger_systemview
)