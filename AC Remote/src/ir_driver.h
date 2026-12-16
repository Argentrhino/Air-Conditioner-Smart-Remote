#pragma once
struct AC_IR_PACKET {
  bool power;
  bool wet_mode;
  bool allergen_clr;
  bool clean_scheduled;
  int power_mode;
  int mode_index;
  int temp_or_offset;
  int fan_speed;
  int swing_v;
  int swing_h;
};
void initialise_IR();
int Read_IR_Demodulator();
AC_IR_PACKET Build_Packet();
void Send_Packet(const AC_IR_PACKET& pkt);
