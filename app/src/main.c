/*
 * main.c
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>
#include <inttypes.h>

#include "BTN.h"
#include "LED.h"

#define SLEEP_MS   1

int i = 0, x = 0, z = 0, a = 0;
int wake_up = 1, idle_state = 0, pwd_state = 0, new_pwd_state = 0;
int count1 = 0, count2 = 0;
int pass [6];

int attempt [6];

int main(void)
{
  if (0>BTN_init()) {
    return 0;
  }
  if (0>LED_init()) {
    return 0;
  }
  
  while(1){
    printk("Good Morning! Now in Wake up state \n");
    LED_toggle(LED3);
    while (wake_up == 1) {
      if (BTN_check_clear_pressed(BTN3)) {
        wake_up = 0;
        new_pwd_state = 1;
        LED_toggle(LED0);
        LED_toggle(LED1);
        LED_toggle(LED2);
      }
      if (i==3000) {
        wake_up = 0;
        pwd_state = 1;
        LED_toggle(LED3);
        printk("Auto Entering Password Phase!\n");
      }
      else {
        k_msleep(SLEEP_MS);
        i++;
      }
    }

    x = 0;

    if (new_pwd_state == 1) {
      printk("Set a New Password!\n");
    }
    while (new_pwd_state == 1) {
      int y = 0; 
      if (BTN_check_clear_pressed(BTN0)) {
        y = 1;
        count1++;
      }
      else if (BTN_check_clear_pressed(BTN1)) {
        y = 2;
        count1++;
      }
      else if (BTN_check_clear_pressed(BTN2)) {
        y = 3;
        count1++;
      }
      if (BTN_check_clear_pressed(BTN3)) {
        new_pwd_state = 0;
        pwd_state = 1;
        printk("NEW PASSWORD ENTERED!\n");
        LED_blink(LED0,LED_16HZ);
        LED_blink(LED1,LED_16HZ);
        LED_blink(LED2,LED_16HZ);
        LED_blink(LED3,LED_16HZ);
        k_msleep(SLEEP_MS*2000);
        LED_toggle(LED0);
        LED_toggle(LED1);
        LED_toggle(LED2);
        LED_toggle(LED3);
      }
      switch(y){
        case(1):
          pass[x] = 1;
          x++;
          break;
        case(2):
          pass[x] = 2;
          x++;
          break;
        case(3):
          pass[x] = 2;
          x++;
          break;
      }
    }

    printk("Enter the password now:\n");
    while(pwd_state == 1){
      int y = 0; 
      if (BTN_check_clear_pressed(BTN0)) {
        y = 1;
        count2++;
      }
      else if (BTN_check_clear_pressed(BTN1)) {
        y = 2;
        count2++;
      }
      else if (BTN_check_clear_pressed(BTN2)) {
        y = 3;
        count2++;
      }
      switch(y) {
        case(1):
          attempt[z] = 1;
          z++;
          break;
        case(2):
          attempt[z] = 2;
          z++;
          break;
        case(3):
          attempt[z] = 3;
          z++;
          break;
      }
      if (BTN_check_clear_pressed(BTN3)) {
        if (count1 != count2){
        printk("Passwords Different Lengths!Try again!\n");
        break;
        }
        if (count1 == count2){
          for(int i = 0; i<=count1; i++) {
            if (pass[i]!= attempt[i]){
              printk("Incorrect Password Try again");
              break;
            }
            else if (pass[count1] == attempt[count1]) {
              printk("Correct! Yippee YAY HOORAY!\n");
              LED_blink(LED0,LED_16HZ);
              LED_blink(LED1,LED_16HZ);
              LED_blink(LED2,LED_16HZ);
              LED_blink(LED3,LED_16HZ);
              k_msleep(SLEEP_MS*2000);
              LED_toggle(LED0);
              LED_toggle(LED1);
              LED_toggle(LED2);
              LED_toggle(LED3);
              printk("Press Button 4 to Restart!\n");
              while(1){
                if (BTN_check_clear_pressed(BTN3)){
                pwd_state = 0;
                wake_up = 1;
                break;
                }
              }
            }
          }
          break;
        }
      }
    }
    return 0;
  }
}
