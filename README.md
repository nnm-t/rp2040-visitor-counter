## 来場者カウンター for 即売会

- あとでちゃんと書く
- 量産する場合は設計からやり直す

### 発案

しーさいど氏 (@SeasideExp) の[このポスト](https://x.com/SeasideExp/status/1992435754606428389)

### 主な部材

秋月電子で一通り揃う

- [Seeed XIAO RP2040](https://akizukidenshi.com/catalog/g/g117044/)
- [RTC-8564NB リアルタイムクロックモジュール](https://akizukidenshi.com/catalog/g/g100233/)
- [MicroSDカードDIP化キット](https://akizukidenshi.com/catalog/g/g105488/)
- 12mm タクトスイッチ x2
- 砲弾型LED x1 x2色
- MicroSDカード (MicroSDXCは不可)
- 単4電池 x2
- CR2032

### 回路図

あとで作図する

### 使い方

- 予めシリアル通信 (115200bps, 改行コード: LF) で時刻設定をしておく
  - 時刻設定が済んでいない状態 (またはバックアップ用のCR2032が未装着or交換した) で起動すると、XIAOの赤色LEDが点灯
  - 時刻の取得: `get`
  - 時刻の設定: `set 20XX/XX/XX XX:XX:XX`
- MicroSDカードを装着して電源を入れる
  - SDXCカードは使用不可
  - SDカードを認識するとXIAOの青色LEDが点灯
- 2つのスイッチのうちいずれかを押下すると、MicroSDカードに時刻と押下したスイッチの種別が、日付別のCSVファイルに1行ずつ記録される
  - チャタリング防止機能つき。基板上のLEDが消灯するまで次のスイッチ操作を受け付けない
  - 記録中はXIAOの緑色LEDが点灯
- USBと電池の両方から給電すると故障のおそれあり