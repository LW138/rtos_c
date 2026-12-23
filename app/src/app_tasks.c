#include "tasks/task.h"
#include "tasks/task_manager.h"

#include "audio/mic.h"
#include "mqtt/mqtt.h"

static void mic_task_entry(void *args)
{
    (void)args;
    mic_read();
}

static void audio_task_entry(void *args)
{
    (void)args;
    audio_threshold_check();
}

static void mqtt_task_entry(void *args)
{
    (void)args;
    mqtt_task();
}

void init_app_tasks(void)
{
    task_create(&task_list[0], mic_task_entry, 1, 3, "Mic Reader", NULL);
    change_task_state(&task_list[0], TaskState_Ready, NO_BLOCKING);

    task_create(&task_list[1], audio_task_entry, 2, 2,
                "Audio Threshold Checker", NULL);
    change_task_state(&task_list[1], TaskState_Ready, NO_BLOCKING);

    task_create(&task_list[2], mqtt_task_entry, 3, 4, "MQTT Sender", NULL);
    change_task_state(&task_list[2], TaskState_Ready, NO_BLOCKING);
}