#include "ble_link.h"

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#include "app_config.h"

static BLEServer         *pServer           = nullptr;
static BLECharacteristic *pTxCharacteristic = nullptr;
static BLECharacteristic *pRxCharacteristic = nullptr;

// Written from the BLE task, read from loop().
static volatile bool bleConnected = false;

// ==================== CALLBACKS ====================

namespace {

class SwatchleServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *server) override {
    bleConnected = true;
    Serial.println("BLE: device connected");
  }

  void onDisconnect(BLEServer *server) override {
    bleConnected = false;
    Serial.println("BLE: device disconnected, restarting advertising");
    server->getAdvertising()->start();
  }
};

class SwatchleRxCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) override {
    String value = pCharacteristic->getValue();
    if (value.length() > 0) {
      Serial.print("BLE RX: ");
      Serial.println(value);
      // parse BLE commands here if needed
    }
  }
};

}  // namespace

// ==================== PUBLIC API ====================

void bleBegin() {
  BLEDevice::init(DEVICE_NAME);

  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new SwatchleServerCallbacks());

  BLEService *pService = pServer->createService(BLE_SERVICE_UUID);

  // TX characteristic (notify to phone)
  pTxCharacteristic = pService->createCharacteristic(
      BLE_CHAR_TX_UUID,
      BLECharacteristic::PROPERTY_NOTIFY
  );
  pTxCharacteristic->addDescriptor(new BLE2902());

  // RX characteristic (write from phone)
  pRxCharacteristic = pService->createCharacteristic(
      BLE_CHAR_RX_UUID,
      BLECharacteristic::PROPERTY_WRITE
  );
  pRxCharacteristic->setCallbacks(new SwatchleRxCallbacks());

  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(BLE_SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);
  pAdvertising->setMaxPreferred(0x12);

  BLEDevice::startAdvertising();
  Serial.println("BLE: advertising started");
}

bool bleIsConnected() {
  return bleConnected;
}

void bleSendColor(const RgbColor &c) {
  if (!bleConnected || pTxCharacteristic == nullptr) return;

  const String hex = colorToHex(c);
  pTxCharacteristic->setValue((uint8_t *)hex.c_str(), hex.length());
  pTxCharacteristic->notify();

  Serial.print("BLE TX color: ");
  Serial.println(hex);
}
