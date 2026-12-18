#include <WiFi.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <Firebase_ESP_Client.h>
#include <addons/TokenHelper.h>
#include <addons/RTDBHelper.h>
#include <vector>
#include <algorithm>
#include "time.h"

/* ================= WIFI ================= */
#include "secrets.h"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

BLEScan* pBLEScan;

/* ================= TARGET ================= */
String targetSubject = "00422012";
String targetRoom = "9524";

/* ================= TIME ================= */
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 7 * 3600;
const int   daylightOffset_sec = 0;

/* ================= STUDENT LIST ================= */
std::vector<String> studentList;

/* ================= BLE CALLBACK ================= */
class MyAdvertisedDeviceCallbacks : public BLEAdvertisedDeviceCallbacks {
  void onResult(BLEAdvertisedDevice advertisedDevice) {

    if (!advertisedDevice.haveServiceUUID()) return;

    String foundUUID = advertisedDevice.getServiceUUID().toString().c_str();

    if (foundUUID.length() != 36) return;

    int firstDash = foundUUID.indexOf('-');
    int secondDash = foundUUID.indexOf('-', firstDash + 1);
    int lastDash = foundUUID.lastIndexOf('-');

    String subjectCode = foundUUID.substring(0, firstDash);
    String roomCode = foundUUID.substring(firstDash + 1, secondDash);
    String studentID = foundUUID.substring(lastDash + 1);

    while (studentID.startsWith("0")) {
      studentID.remove(0, 1);
    }

    if (subjectCode == targetSubject && roomCode == targetRoom) {

      if (std::find(studentList.begin(), studentList.end(), studentID) == studentList.end()) {
        studentList.push_back(studentID);
        Serial.println("Student Added: " + studentID);
      }
    }
  }
};

/* ================= SETUP ================= */
void setup() {

  Serial.begin(115200);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");

  /* TIME */
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  /* FIREBASE CONFIG */
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  config.token_status_callback = tokenStatusCallback;

  Firebase.signUp(&config, &auth, "", "");
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  while (!Firebase.ready()) {
    delay(500);
  }

  Serial.println("Firebase Ready!");

  /* BLE */
  BLEDevice::init("");
  pBLEScan = BLEDevice::getScan();
  pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
  pBLEScan->setActiveScan(true);
}

/* ================= LOOP ================= */
void loop() {

  pBLEScan->start(2, false);
  pBLEScan->clearResults();

  if (Firebase.ready() && studentList.size() > 0) {

    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) {
      Serial.println("Time Error");
      return;
    }

    char dateString[15];
    strftime(dateString, sizeof(dateString), "%Y-%m-%d", &timeinfo);

    char timeString[10];
    strftime(timeString, sizeof(timeString), "%H:%M:%S", &timeinfo);

    for (String student : studentList) {

      String path = "attendance/";
      path += String(dateString) + "/";
      path += targetSubject + "/";
      path += targetRoom + "/";
      path += student;

      if (Firebase.RTDB.setString(&fbdo, path + "/time", String(timeString))) {
        Serial.println("Uploaded: " + student);
      } else {
        Serial.println("Upload Failed:");
        Serial.println(fbdo.errorReason());
      }
    }

    studentList.clear();
  }
}
