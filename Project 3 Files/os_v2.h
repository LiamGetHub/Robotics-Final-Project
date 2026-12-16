// function definitions in osasm.s
void OS_DisableInterrupts(void); // Disable interrupts
void DisableInterrupts(void);
void OS_EnableInterrupts(void);  // Enable interrupts
void EnableInterrupts(void);
int32_t StartCritical(void);
void EndCritical(int32_t primask);
void Clock_Init(void);
void StartOS(void);
void Scheduler(void);
void OS_InitSemaphore(int32_t *Sem, int32_t val);

//functions defined in os_v2.h
void OS_Suspend(void);
void OS_Wait(int32_t *s);
void OS_Signal(int32_t *s);
void OS_Sleep(uint32_t SleepCtr);
void Scheduler(void);
void SendMail(uint32_t data);
uint32_t RecvMail(void);
void OS_InitSemaphore(int32_t *Sem, int32_t val);
void OS_FIFO_Init(void);
int OS_FIFO_Put(uint32_t data);
uint32_t OS_FIFO_Get(void);
void OS_Init(void);
void SetInitialStack(int i);
int OS_AddThreads(void(*task0)(void), void(*task1)(void), void(*task2)(void), void (*task3) (void) );
void OS_Launch(uint32_t theTimeSlice);
void Clock_Init(void);
