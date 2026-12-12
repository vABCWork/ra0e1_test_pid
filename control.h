
#define TEMP_RANGE 200.0

extern  uint8_t  mode_run_stop;
extern  uint8_t  pre_mode_run_stop;
extern  uint8_t  mode_auto_manual;
extern  uint8_t  pre_mode_auto_manual;

extern float32_t  pid_pv_temp;    
extern float32_t  pre_pid_pv_temp;    
extern float32_t  pid_sv_temp;

extern float32_t   pid_mv;
extern float32_t manual_mv;
extern float32_t pid_mv_percent;

extern float32_t  pid_kp;
extern float32_t  pid_i;
extern float32_t  pid_d;

void temp_control(void);
void pid_para_ini(void);
void pid_control(void);
