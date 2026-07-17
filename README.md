# 8-Bit SAP-1 CPU Simulator

An educational, hardware-accurate 8-bit CPU simulator based on the classic **SAP-1 (Simple-As-Possible 1)** architecture[cite: 1]. Developed from scratch in C++ utilizing Object-Oriented Programming (OOP) principles, this emulator models individual physical hardware components and control lines rather than acting as a high-level loose script interpreter[cite: 1]. The real-time interactive graphical user interface is built natively using the **Win32 API**[cite: 1].

## 🚀 Key Features
* **Bare-Metal Simulation:** Accurate replication of the exact clock-cycle timing states ($T_1$ to $T_6$) of a physical microprocessor[cite: 1].
* **Modular Hardware Objects:** Clean object models for the Common 8-Bit Bus, Program Counter (PC), Memory Address Register (MAR), 16x8 RAM, Instruction Register (IR), Accumulator (ACC), B-Register, Output Register, and the Control Unit[cite: 1].
* **Dynamic Flag Latching:** Status Flags ($C$ for Carry, $Z$ for Zero) are safely "latched" and finalized only during the $T_6$ state via specific validation parameters, eliminating intermediate clock instability[cite: 1].
* **Hardware-Constrained Memory:** A 16-word RAM layout bounded strictly at the hardware level using bitwise address masking (`address & 0x0F`) to simulate physical memory line limitations[cite: 1].

## 🧮 Hardware Constraints & Handling Border Cases

This simulator operates under strict, low-level hardware constraints to mirror real microprocessors[cite: 1]:
* **Modular Arithmetic ($\text{Mod } 256$):** Since the Common Bus, Accumulator, and registers are strictly limited to an 8-bit data width, mathematical results exceeding $255$ are bound by modular truncation[cite: 1].
* **The Boundary Test Case ($255 + 255 = 254$):** When executing an arithmetic boundary operation such as $255 + 255$, the theoretical mathematical result is $510$. However, due to physical 8-bit hardware limits, the system correctly truncates the upper overflow bits, storing the value as **`254`** ($510 \pmod{256} = 254$). Simultaneously, the internal ALU catches this overflow condition and successfully pulls the **`Carry [C]` flag to `HIGH` (1)**, validating exact microarchitectural fidelity[cite: 1].

## 📁 Project Structure
* `ALU.h` - Contains the internal arithmetic logic unit, flag configurations, and operational states[cite: 1].
* `CPU.h` / `CPU.cpp` - Drives the primary machine timing loop, executing instructions through state transitions ($T_1$-$T_6$)[cite: 1].
* `Register.h` / `Register.cpp` - Implements the structural layout for core storage buffers and independent registers[cite: 1].
* `RAM.h` - Simulates the hardware-masked 16x8 main memory matrix[cite: 1].
* `Bus.h` - Defines the centralized 8-bit parallel communication network lines[cite: 1].
* `main.cpp` - Manages the native Win32 API window loop, updating the interactive dashboard in real-time[cite: 1].

## 🔨 How to Build and Run
1. Open Microsoft Visual Studio[cite: 1].
2. Load the solution file: `8_bit_CPu.sln`[cite: 1].
3. Set the build configuration to `Debug` or `Release` under `x64` platform.
4. Build the project (`Ctrl + Shift + B`) and hit **Run** (`F5`).

---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

# 8-Bit SAP-1 İşlemci Simülatörü

Klasik **SAP-1 (Simple-As-Possible 1)** mimarisine dayalı, donanım seviyesinde yüksek doğrulukla çalışan eğitici bir 8-bit CPU simülatörüdür[cite: 1]. Nesne Yönelimli Programlama (OOP) prensipleri kullanılarak C++ diliyle sıfırdan geliştirilen bu emülatör, yüksek seviyeli gevşek bir yorumlayıcı gibi davranmak yerine bağımsız fiziksel donanım bileşenlerini ve kontrol hatlarını birebir modeller[cite: 1]. Gerçek zamanlı interaktif grafik arayüzü doğrudan **Win32 API** kullanılarak inşa edilmiştir[cite: 1].

## 🚀 Öne Çıkan Özellikler
* **Bare-Metal Simülasyon:** Fiziksel bir mikroişlemcinin saat vuruşu zamanlama adımlarının ($T_1$ ila $T_6$) birebir simüle edilmesi[cite: 1].
* **Modüler Donanım Nesneleri:** Ortak 8-Bit Veri Yolu (Bus), Program Sayacı (PC), Bellek Adres Yazmacı (MAR), 16x8 RAM, Komut Yazmacı (IR), Akümülatör (ACC), B-Yazmacı, Çıkış Yazmacı ve Kontrol Birimi için temiz nesne modelleri[cite: 1].
* **Dinamik Bayrak Kilitleme:** Durum Bayrakları ($Carry$/Elde ve $Zero$/Sıfır), ara saat vuruşu kararsızlıklarını engellemek adına özel doğrulama parametreleri ile yalnızca $T_6$ fazında güvenli bir şekilde kilitlenir (`lacked`)[cite: 1].
* **Donanım Kısıtlı Bellek:** Fiziksel adres hattı sınırlarını taklit etmek amacıyla bit düzeyinde adres maskeleme yöntemiyle (`address & 0x0F`) donanım düzeyinde sınırlandırılmış 16 kelimelik RAM uzayı[cite: 1].

## 🧮 Donanımsal Kısıtlar ve Sınır Durumların Yönetimi

Bu simülatör, gerçek mikroişlemcileri yansıtmak adına katı donanım kısıtlamaları altında çalışır[cite: 1]:
* **Modüler Aritmetik ($\text{Mod } 256$):** Ortak Veri Yolu, Akümülatör ve yazmaçlar katı bir şekilde 8-bit veri genişliğiyle sınırlandırıldığından, $255$'i aşan matematiksel sonuçlar modüler kırpılmaya uğrar[cite: 1].
* **Sınır Değer Test Senaryosu ($255 + 255 = 254$):** Sistemde $255 + 255$ gibi sınır bir aritmetik işlem yürütüldüğünde teorik matematiksel sonuç $510$ olur. Ancak, fiziksel 8-bitlik donanım limitleri nedeniyle sistem üst taşma bitlerini kırparak değeri bellekte **`254`** olarak saklar ($510 \pmod{256} = 254$). Eş zamanlı olarak, dahili ALU bu taşma durumunu yakalar ve **`Carry [C]` bayrağını başarıyla `HIGH` (1)** seviyesine çekerek mikro-mimari düzeyindeki doğruluğu kanıtlar[cite: 1].

## 📁 Proje Yapısı
* `ALU.h` - Dahili aritmetik mantık birimini, bayrak yapılandırmalarını ve işlem lojiklerini içerir[cite: 1].
* `CPU.h` / `CPU.cpp` - Ana makine zamanlama döngüsünü yöneterek komutları $T_1$-$T_6$ adımları arasında yürütür[cite: 1].
* `Register.h` / `Register.cpp` - Temel saklama tamponlarının ve bağımsız yazmaçların yapısal tasarımlarını uygular[cite: 1].
* `RAM.h` - Donanım maskeli 16x8 ana bellek matrisini simüle eder[cite: 1].
* `Bus.h` - Merkezi 8-bit paralel iletişim ağı hatlarını tanımlar[cite: 1].
* `main.cpp` - Win32 API pencere döngüsünü yönetir ve interaktif kontrol panelini gerçek zamanlı günceller[cite: 1].

## 🔨 Nasıl Derlenir ve Çalıştırılır
1. Microsoft Visual Studio'yu açın[cite: 1].
2. Çözüm dosyasını yükleyin: `8_bit_CPu.sln`[cite: 1].
3. Derleme yapılandırmasını `x64` platformu altında `Debug` veya `Release` olarak ayarlayın.
4. Projeyi derleyin (`Ctrl + Shift + B`) ve **Çalıştır** (`F5`) butonuna basın.
