#ifndef UI_BRIDGE_H
#define UI_BRIDGE_H

void display_update_task_start(void);

typedef enum {
    DAY_HISTORY,
    WEEK_HISTORY,
    MONTH_HISTORY
} change_show_history;

void show_history(change_show_history history_type);

void confirm_init_success(void);
void confirm_deinit_success(void);

void set_log_interval(void);
void set_date_time(void);

#endif