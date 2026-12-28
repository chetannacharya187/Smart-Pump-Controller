#include <Arduino.h>
#include <Wire.h>
#include "Display.h"
#include "Config.h"
#include "Globals.h"

unsigned long lastLcdUpdate = 0;
unsigned long lastRow3Cycle = 0;
bool showYesterday = false;

String padLine(String txt) {
  if (txt.length() > 20) txt = txt.substring(0, 20);
  while(txt.length() < 20) { txt += " "; }
  return txt;
}

void setupDisplay() {
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("System Booting...");
}

void updateDisplay(unsigned long currentMillis) {
  if (currentMillis - lastLcdUpdate >= 1000) {
    lastLcdUpdate = currentMillis;
    
    // Row 0: Volume & %
    String r0 = "TANK:";
    if (currentTankDistance == -1) {
      r0 += " --% (ERROR)";
    } else {
      int curVol = (TANK_EMPTY_CM - currentTankDistance) * LITERS_PER_CM;
      if (curVol < 0) curVol = 0;
      r0 += String(currentTankPercent) + "% (" + String(curVol) + "L)";
    }

    // Row 1: Sump Safety
    String r1 = "SUMP: ";
    if (flowLockout) {
      r1 += "DRY RUN ERROR!";
    } else if (!sumpHasWater) {
      if (sumpLockedOut) r1 += "EMPTY (TIMER)";
      else r1 += "EMPTY";
    } else { 
      if (sumpLockedOut) r1 += "RECOVERING...";
      else r1 += "WATER AVAIL";
    }

    // Row 2: Today Pump Runs & Total Runtime (minutes)
    String r2 = "TODAY: " + String(todayRuns) + " RUNS (" + String(todayRunTime / 60) + "m)";

    // Row 3: Cycling Yesterday Runs & Last Run (2 States)
    static int row3State = 0;
    if (currentMillis - lastRow3Cycle >= 7000) {
      lastRow3Cycle = currentMillis;
      row3State = (row3State + 1) % 2;
    }
    
    String r3 = "";
    if (row3State == 0) {
      r3 = "YEST: " + String(yesterdayRuns) + " RUNS (" + String(yesterdayRunTime / 60) + "m)";
    } else {
      if (lastRunDuration == 0) r3 = "LAST RUN: NEVER";
      else r3 = "RUN: " + lastRunTime + " (" + String(lastRunDuration / 60) + "m)";
    }

    lcd.setCursor(0, 0); lcd.print(padLine(r0));
    lcd.setCursor(0, 1); lcd.print(padLine(r1));
    lcd.setCursor(0, 2); lcd.print(padLine(r2));
    lcd.setCursor(0, 3); lcd.print(padLine(r3));
  }
}