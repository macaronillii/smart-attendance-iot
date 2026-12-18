# Smart Attendance System (IoT)

ระบบเช็กชื่อเข้าชั้นเรียนที่ประยุกต์ใช้ Internet of Things (IoT) ร่วมกับ Bluetooth Low Energy (BLE) และ QR Code โดยใช้ ESP32 ตรวจจับสัญญาณจากโทรศัพท์และส่งข้อมูลผ่าน Wi-Fi ไปยัง Firebase Realtime Database พร้อมเว็บแดชบอร์ดสำหรับตรวจสอบเวลาเข้าเรียนและส่งออกรายงาน

## ฟีเจอร์หลัก

- เช็กชื่อผ่าน Bluetooth Low Energy (BLE) ด้วย ESP32
- สร้าง QR Code สำหรับเช็กชื่อตามรายวิชา ห้องเรียน และวันที่
- ตรวจสอบรหัสวิชาและห้องเรียนจาก Service UUID
- กรองข้อมูลซ้ำภายในรอบการสแกน
- บันทึกเวลาเข้าเรียนผ่าน Firebase Realtime Database
- ตรวจสอบข้อมูลการเข้าเรียนผ่าน Web Dashboard
- สรุปข้อมูลการเข้าเรียนและส่งออกรายงานเป็น PDF และ Excel

## สถาปัตยกรรมระบบ

| ส่วนประกอบ | หน้าที่ |
| --- | --- |
| Smartphone | ส่งสัญญาณ BLE หรือเช็กชื่อผ่าน QR Code |
| ESP32 | ตรวจจับและประมวลผลข้อมูลจากสัญญาณ BLE |
| Wi-Fi | ส่งข้อมูลจาก ESP32 ไปยังฐานข้อมูล |
| Firebase | จัดเก็บข้อมูลการเข้าเรียน |
| Web Dashboard | แสดงข้อมูลและจัดทำรายงาน |

## ความปลอดภัยและความเป็นส่วนตัว

ระบบคัดกรองสัญญาณ BLE ตามรหัสวิชาและห้องเรียน พร้อมตรวจสอบข้อมูลซ้ำภายในรอบการสแกน และจับคู่รหัสนักศึกษากับรายชื่อในระบบ

แนวทางพัฒนาต่อคือการเพิ่มระบบยืนยันตัวตน (Authentication) และการควบคุมสิทธิ์การเข้าถึง (Access Control) เพื่อเพิ่มความน่าเชื่อถือของข้อมูลการเข้าเรียนและลดความเสี่ยงจากการเช็กชื่อแทนกัน

## เทคโนโลยีที่ใช้

| Category | Technologies |
| --- | --- |
| Hardware | ESP32 |
| Programming Languages | C++, JavaScript |
| Frontend | Vue.js 3, HTML, CSS, Vite |
| Wireless Communication | BLE, Wi-Fi |
| Database | Firebase Realtime Database |
| Mobile Prototype | Capacitor, Android |
| Reporting | jsPDF, SheetJS |

## ทดลองใช้งาน

<details>
<summary>วิธีติดตั้งและเปิดเว็บไซต์</summary>

```bash
npm ci
npm run dev
```

โหมดทดลองใช้ข้อมูลนักศึกษาสมมติและจัดเก็บข้อมูลผ่าน localStorage สามารถทดลองเช็กชื่อผ่าน QR Code ในเบราว์เซอร์เดียวกันได้โดยไม่ต้องเชื่อมต่อ ESP32 หรือ Firebase

</details>

<details>
<summary>การทดสอบระบบ</summary>

```bash
node --test demo.test.js
npm run build
```

ผ่านการทดสอบการสร้างเว็บและการบันทึกข้อมูลจำลอง ส่วนการเชื่อมต่อ ESP32, Android และ Firebase ร่วมกันยังต้องทดสอบเพิ่มเติม

</details>
