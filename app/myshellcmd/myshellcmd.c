#include "FreeRTOS.h"
#include "task.h"
#include "shell.h"
#include "myshellcmd.h"

void shell_show_mem(int argc, char *argv[])
{
    Shell *shell = shellGetCurrent();
    UBaseType_t task_count;
    TaskStatus_t *task_status;
    UBaseType_t real_task_count;
    UBaseType_t i;

    (void)argc;
    (void)argv;

    task_count = uxTaskGetNumberOfTasks();
    if (task_count == 0)
    {
        shellPrint(shell, "no task found\r\n");
        return;
    }

    task_status = pvPortMalloc(task_count * sizeof(TaskStatus_t));
    if (task_status == NULL)
    {
        shellPrint(shell, "alloc failed\r\n");
        return;
    }

    real_task_count = uxTaskGetSystemState(task_status, task_count, NULL);

    shellPrint(shell, "task stack high watermark:\r\n");
    shellPrint(shell, "name             words    bytes\r\n");
    for (i = 0; i < real_task_count; i++)
    {
        UBaseType_t words = uxTaskGetStackHighWaterMark(task_status[i].xHandle);
        uint32_t bytes = (uint32_t)words * sizeof(StackType_t);
        shellPrint(shell, "%-16s %-8u %-8u\r\n",
                   task_status[i].pcTaskName,
                   (unsigned int)words,
                   (unsigned int)bytes);
    }

    vPortFree(task_status);
}

static uint32_t find_prev_counter(const TaskStatus_t *prev, UBaseType_t prev_num, TaskHandle_t h)
{
    UBaseType_t i;
    for (i = 0; i < prev_num; i++)
    {
        if (prev[i].xHandle == h)
        {
            return prev[i].ulRunTimeCounter;
        }
    }
    return 0;
}

void shell_show_cpu(int argc, char *argv[])
{
    Shell *shell = shellGetCurrent();
    UBaseType_t n1, n2, i;
    TaskStatus_t *s1 = NULL, *s2 = NULL;
    uint32_t t1 = 0, t2 = 0, dt_total;
    TaskHandle_t idle = xTaskGetIdleTaskHandle();
    uint32_t idle_dt = 0;

    (void)argc;
    (void)argv;

    n1 = uxTaskGetNumberOfTasks() + 4;
    s1 = pvPortMalloc(n1 * sizeof(TaskStatus_t));
    if (s1 == NULL) { shellPrint(shell, "alloc failed\r\n"); return; }
    n1 = uxTaskGetSystemState(s1, n1, &t1);

    vTaskDelay(pdMS_TO_TICKS(1000));   // 1s 采样窗口

    n2 = uxTaskGetNumberOfTasks() + 4;
    s2 = pvPortMalloc(n2 * sizeof(TaskStatus_t));
    if (s2 == NULL) { vPortFree(s1); shellPrint(shell, "alloc failed\r\n"); return; }
    n2 = uxTaskGetSystemState(s2, n2, &t2);

    dt_total = t2 - t1;   // uint32_t 差分可容忍一次回绕
    if (dt_total == 0)
    {
        shellPrint(shell, "runtime delta is 0\r\n");
        vPortFree(s1); vPortFree(s2);
        return;
    }

    shellPrint(shell, "task cpu usage (1s window):\r\n");
    shellPrint(shell, "name             usage\r\n");

    for (i = 0; i < n2; i++)
    {
        uint32_t prev = find_prev_counter(s1, n1, s2[i].xHandle);
        uint32_t dt = s2[i].ulRunTimeCounter - prev;
        uint32_t x100 = (uint32_t)(((uint64_t)dt * 10000ULL) / dt_total);

        if (s2[i].xHandle == idle) { idle_dt = dt; }

        shellPrint(shell, "%-16s %u.%02u%%\r\n",
                   s2[i].pcTaskName,
                   (unsigned int)(x100 / 100),
                   (unsigned int)(x100 % 100));
    }

    {
        uint32_t cpu_x100 = 10000U - (uint32_t)(((uint64_t)idle_dt * 10000ULL) / dt_total);
        shellPrint(shell, "total cpu usage  : %u.%02u%%\r\n",
                   (unsigned int)(cpu_x100 / 100),
                   (unsigned int)(cpu_x100 % 100));
    }

    vPortFree(s1);
    vPortFree(s2);
}

