#ifndef TASK_GUI_H
#define TASK_GUI_H 

void guiTaskInit(void);
void guiTaskDestroy(void);

void vLog(const char *const str,
             unsigned int severity,
             unsigned int timestamp);


#endif