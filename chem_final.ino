#include <Wire.h>      // 引入 I2C 通訊函式庫
#include <BH1750.h>    // 引入 BH1750 感測器的專用驅動函式庫

BH1750 lightMeter;     // 宣告 BH1750 感測器物件

unsigned long previousMillis = 0; // 記錄上一次成功讀取數據的時間戳記
const long interval = 1000;       // 設定採樣時間間隔為 1000 毫秒（每 1 秒讀取一次）

void setup() {
  Serial.begin(115200); // 初始化序列埠

  // 初始化 ESP32-S3 的硬體 I2C 總線（SDA=38, SCL=39）
  Wire.begin(38, 39);

  // 啟動 BH1750 感測器
  if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
    Serial.println("【系統提示】BH1750 初始化成功！");
  } else {
    Serial.println("【錯誤】BH1750 初始化失敗，請檢查接線。");
    while (1); 
  }

  // 倒數計時 5 秒
  Serial.println("5"); delay(1000);
  Serial.println("4"); delay(1000);
  Serial.println("3"); delay(1000);
  Serial.println("2"); delay(1000);
  Serial.println("1"); delay(1000);

  // 倒數結束，吐出「開始」通知 Python 啟動錄製
  Serial.println("開始"); 
  
  previousMillis = millis(); 
}

void loop() {
  unsigned long currentMillis = millis(); // 取得開機總毫秒數

  // 每隔 1 秒執行一次
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis; 

    float I_current = lightMeter.readLightLevel(); // 讀取當前光強（Lux）

    // 乾淨格式化輸出：時間,Lux（用逗號隔開，最後換行）
    Serial.print(currentMillis / 1000); // 1. 時間(秒)
    Serial.print(",");
    Serial.println(I_current, 4);       // 2. 當前光強（保留小數點後 4 位）
  }
}
