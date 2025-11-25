## 来場者カウンター for 即売会

あとでちゃんと書く

### 発案

しーさいど氏 (@SeasideExp) の[このポスト](https://x.com/SeasideExp/status/1992435754606428389)

### 主な部材

秋月電子で一通り揃います

- [Seeed XIAO RP2040](https://akizukidenshi.com/catalog/g/g117044/)
- [RTC-8564NB リアルタイムクロックモジュール](https://akizukidenshi.com/catalog/g/g100233/)
- [MicroSDカードDIP化キット](https://akizukidenshi.com/catalog/g/g105488/)
- MicroSDカード (MicroSDXCは不可)
- 単4電池 x2
- CR2032

### 使い方

- 予めシリアル通信 (115200bps) で時刻設定をしておく
- MicroSDカードを装着して電源を入れる
- 2つのスイッチのうちいずれかを押下すると、MicroSDカードに時刻と押下したスイッチの種別が、日付別のCSVファイルに1行ずつ記録される
  - チャタリング防止機能つき
- USBと電池の両方から給電すると故障のおそれあり
