#define TAG "MAIN"

#include "BlitzConfig.h"
#include "OutputController.h"
#include "NetworkManager.h"
#include "Logger.h"

#include <Arduino.h>


OutputController output;
InputHandler input;
BlitzGameEngine blitzzGame;
NetworkManager network;

void setup() {
  Serial.begin(115200);
  delay(2000);
  LOG_INFO(TAG, "BOOTED UP...");
  input.init();
  output.init();
  network.init();
}

void loop() {
  input.update();
  blitzzGame.update(input);
  output.update(blitzzGame);
  network.update();
  if(blitzzGame.consumeScoreUploadRequest())
  {
    network.syncLeaderboard(blitzzGame.getPlayerName(), blitzzGame.getGameScore());
  }
}
