
extern  uint8_t  ch0_open_err[4];
extern  uint8_t  ch1_open_err[4];

extern	float32_t slg_ch0_temp[4];
extern	float32_t slg_ch1_temp[4];
extern  float32_t slg_ch2_temp[4];   
extern  float32_t slg_ch3_temp[4];


void slg_temp_cal(uint8_t slg_index);

void thermistor_temp_cal(uint8_t slg_index);
void thermistor_temp_cal_ad_12bit(uint8_t slg_index);

void thermistor_thermo_volt(uint8_t slg_index);

void thermo_couple_volt(uint8_t slg_index);
void thermo_couple_volt_ad_12bit(uint8_t slg_index);

float32_t  thermo_couple_temp( float32_t e_mv); 