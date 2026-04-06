
#include "BlitzConfig.h"
#include "OutputController.h"
#include "NetworkManager.h"

#include <Arduino.h>


OutputController output;
InputHandler input;
BlitzGameEngine blitzzGame;
NetworkManager network;

void setup() {
  Serial.begin(9600);
  delay(2000);
  Serial.println("BOOTED UP...");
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
