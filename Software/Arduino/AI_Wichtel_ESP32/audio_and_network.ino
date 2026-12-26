void startMic() {
  i2sMic.setPins(I2S_MIC_SCK, I2S_MIC_WS, -1, I2S_MIC_SD);
  i2sMic.begin(I2S_MODE_STD, sampleRate, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT);
}

void writeWavHeader(uint8_t* header, int dataSize) {
  int fileSize = dataSize + 36;
  memcpy(header, "RIFF", 4);
  *(int*)(header + 4) = fileSize;
  memcpy(header + 8, "WAVEfmt ", 8);
  *(int*)(header + 16) = 16;
  *(short*)(header + 20) = 1;
  *(short*)(header + 22) = 1;
  *(int*)(header + 24) = sampleRate;
  *(int*)(header + 28) = sampleRate * 2;
  *(short*)(header + 32) = 2;
  *(short*)(header + 34) = 16;
  memcpy(header + 36, "data", 4);
  *(int*)(header + 40) = dataSize;
}

void streamHttpAudio(HTTPClient& http, WiFiClient& client, bool withMouthAnimation) {
  http.setTimeout(8000);
  client.setTimeout(8000);

  i2sMic.end();
  delay(20);
  i2sSpk.setPins(I2S_SPK_BCLK, I2S_SPK_LRC, I2S_SPK_DIN, -1);
  i2sSpk.begin(I2S_MODE_STD, 24000, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO);

  uint8_t silence[480] = {0};
  for (int i = 0; i < 6; i++) i2sSpk.write(silence, sizeof(silence));

  int totalLenAudio = http.getSize();
  WiFiClient* stream = http.getStreamPtr();
  unsigned long startWait = millis();
  while (stream->available() < 512 && millis() - startWait < 4000) {
    delay(5);
    yield();
  }

  uint8_t wavHeader[44];
  int headerRead = 0;
  unsigned long headerStart = millis();
  while (headerRead < 44 && (millis() - headerStart < 2000)) {
    if (stream->available()) {
      headerRead += stream->readBytes(wavHeader + headerRead, 44 - headerRead);
    } else {
      delay(1);
      yield();
    }
  }

  int bytesPlayed = 44;
  uint8_t buf[1024];
  unsigned long lastData = millis();
  unsigned long lastLedUpdate = 0;
  unsigned long pressStart = 0;
  float smoothLevel = 30.0;
  int fadeSamples = 0;
  const int FADE_TOTAL = 240;

  while ((totalLenAudio < 0 || bytesPlayed < totalLenAudio) && (millis() - lastData < 4000)) {
    if (isPostPressed() || isFirePressed()) {
      if (pressStart == 0) pressStart = millis();
      if (millis() - pressStart > 180) {
        http.end();
        while (isPostPressed() || isFirePressed()) {
          delay(10);
          yield();
        }
        delay(150);
        break;
      }
    } else {
      pressStart = 0;
    }

    if (stream->available()) {
      size_t n = stream->readBytes(buf, sizeof(buf));
      if (n > 0) {
        int16_t* samples = (int16_t*)buf;
        int sampleCount = n / 2;

        for (int s = 0; s < sampleCount && fadeSamples < FADE_TOTAL; s++, fadeSamples++) {
          samples[s] = (int16_t)((samples[s] * fadeSamples) / FADE_TOTAL);
        }

        i2sSpk.write(buf, n);
        bytesPlayed += n;
        lastData = millis();

        if (millis() - lastLedUpdate > 70) {
          lastLedUpdate = millis();
          if (withMouthAnimation) {
            float rawLevel = constrain(abs(samples[0]) / 60.0, 25.0, 255.0);
            smoothLevel = (smoothLevel * 0.75) + (rawLevel * 0.25);
            CRGB talkColor = blend(FIRE_COLOR_LOW, FIRE_COLOR_HIGH, (uint8_t)smoothLevel);
            setTargetColor(talkColor);
          }
          updateSmoothLeds(45);
        }
      }
    } else if (!http.connected()) {
      break;
    } else {
      delay(2);
    }
    yield();
  }

  for (int i = 0; i < 4; i++) i2sSpk.write(silence, sizeof(silence));
  i2sSpk.end();
  delay(20);
  startMic();
}

void playServerAudio(String endpoint, bool withMouthAnimation) {
  String audioUrl = String(serverUrl);
  audioUrl.replace("/talk", endpoint);

  WiFiClient client;
  HTTPClient http;
  http.setTimeout(10000);

  if (http.begin(client, audioUrl)) {
    int httpCode = http.GET();
    if (httpCode == 200) {
      if (withMouthAnimation) {
        drawTomteEyes(4, 0, 0, 0, -12, false);
        setTargetColor(FIRE_COLOR_HIGH);
        for (int i = 0; i < 10; i++) { updateSmoothLeds(35); delay(10); }
      }
      streamHttpAudio(http, client, withMouthAnimation);
    }
    http.end();
  }
}

void sendAudioToTomte(uint8_t* data, int len) {
  WiFiClient client;
  HTTPClient http;
  http.setTimeout(25000);

  if (http.begin(client, serverUrl)) {
    String boundary = "----ESP32Boundary";
    http.addHeader("Content-Type", "multipart/form-data; boundary=" + boundary);

    String head = "--" + boundary + "\r\nContent-Disposition: form-data; name=\"file\"; filename=\"voice.wav\"\r\nContent-Type: audio/wav\r\n\r\n";
    String tail = "\r\n--" + boundary + "--\r\n";

    int totalLen = head.length() + len + tail.length();
    uint8_t* postBody = (uint8_t*)ps_malloc(totalLen);
    if (!postBody) postBody = (uint8_t*)malloc(totalLen);

    if (postBody) {
      memcpy(postBody, head.c_str(), head.length());
      memcpy(postBody + head.length(), data, len);
      memcpy(postBody + head.length() + len, tail.c_str(), tail.length());

      int httpCode = http.POST(postBody, totalLen);
      free(postBody);

      if (httpCode == 200) {
        drawTomteEyes(4, 0, 0, 0, -12, false);
        setTargetColor(FIRE_COLOR_HIGH);
        for (int i = 0; i < 10; i++) { updateSmoothLeds(35); delay(10); }
        streamHttpAudio(http, client, true);
      } else {
        setTargetColor(CRGB::Red);
        for (int i = 0; i < 15; i++) { updateSmoothLeds(40); delay(10); }
        drawTomteEyes(1, 0, 0, 0, -12, false);
        delay(2000);
      }
    }
    http.end();
  }
}

void handleVoiceRecording() {
  lastActivityTime = millis();
  setTargetColor(CRGB::Green);
  drawTomteEyes(2, 0, -2, 0, -12, false);

  int recordedBytes = 0;
  while (isFirePressed() && recordedBytes < bufferSize) {
    size_t bytesRead = i2sMic.readBytes((char*)(audioBuffer + 44 + recordedBytes), 512);
    recordedBytes += bytesRead;
    if (recordedBytes % 2048 == 0) updateSmoothLeds(35);
  }

  if (recordedBytes > 8000) {
    setTargetColor(CRGB::Purple);
    for (int i = 0; i < 12; i++) { updateSmoothLeds(40); delay(10); }
    drawTomteEyes(3, 4, -3, 0, -12, false);
    writeWavHeader(audioBuffer, recordedBytes);
    sendAudioToTomte(audioBuffer, recordedBytes + 44);
  }
  lastActivityTime = millis();
}
