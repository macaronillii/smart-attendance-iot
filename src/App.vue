<template>

<Checkin v-if="isCheckin"/>

<div v-else class="layout">

<!-- SIDEBAR -->

<div class="sidebar">

<div class="logo">
KKU <small v-if="demo">· DEMO</small>
</div>

<div class="menu">

<button @click="page='check'">เช็คชื่อ</button>
<button @click="page='students'">รายชื่อ</button>


<button @click="page='dev'">ผู้พัฒนา</button>
<button @click="page='qr'">QR Code</button>

</div>

</div>


<!-- MAIN -->

<div class="main">

<div class="header">
<h2>ระบบเช็คชื่อนักศึกษา มหาวิทยาลัยขอนแก่น</h2>
</div>


<!-- PAGE CHECK -->

<div v-if="page=='check'">

<div class="dashboard">

<div class="card">

<h3>Daily Overview</h3>

<p>วันที่: {{ selectedDate || "-" }}</p>
<p>ห้อง: {{ selectedRoom || "-" }}</p>

</div>


<div class="card">

<h3>Attendance Summary</h3>

<div class="summary">

<div class="circle green">
{{ presentPercent }}%
<span>Present</span>
</div>

<div class="circle orange">
{{ latePercent }}%
<span>Late</span>
</div>

<div class="circle gray">
{{ excusedPercent }}%
<span>Excused</span>
</div>

<div class="circle red">
{{ absentPercent }}%
<span>Absent</span>
</div>

</div>

</div>

</div>



<div class="card">

<h3>เช็ครายชื่อ</h3>

<div class="controls">

<select v-model="selectedRoom">
<option disabled value="">เลือกห้อง</option>
<option>9524</option>
<option>9525</option>
</select>

<input type="date" v-model="selectedDate">


<select v-model="startHour">
<option v-for="h in 24" :value="formatNumber(h-1)">
{{ formatNumber(h-1) }}
</option>
</select>

:

<select v-model="startMinute">
<option v-for="m in 60" :value="formatNumber(m-1)">
{{ formatNumber(m-1) }}
</option>
</select>


-

<select v-model="endHour">
<option v-for="h in 24" :value="formatNumber(h-1)">
{{ formatNumber(h-1) }}
</option>
</select>

:

<select v-model="endMinute">
<option v-for="m in 60" :value="formatNumber(m-1)">
{{ formatNumber(m-1) }}
</option>
</select>


<button @click="loadData">
Load
</button>

</div>



<table v-if="students.length">

<thead>

<tr>
<th>Student ID</th>
<th>Time</th>
<th>Status</th>
</tr>

</thead>


<tbody>

<tr v-for="s in students" :key="s.id">

<td>{{ s.id }}</td>
<td>{{ s.time }}</td>

<td :class="statusClass(s.status)">
{{ s.status }}
</td>

</tr>

</tbody>

</table>


<p v-if="students.length==0 && loaded">
No Data
</p>


<div v-if="students.length" class="export">
<button @click="exportSummaryExcel">
Export Summary (Full Term)
</button>

<button @click="exportSummaryPDF">
Export Summary (Full Term PDF)
</button>

<button @click="exportExcel">
Export Excel
</button>

<button @click="exportPDF">
Export PDF
</button>

</div>


</div>

</div>


<!-- PAGE STUDENTS -->

<div v-if="page=='students'" class="card">

<h3>รายชื่อนักศึกษา</h3>

<table border="1" width="100%">
<thead>
<tr>
<th>ลำดับ</th>
<th>รหัสนักศึกษา</th>
<th>ชื่อ</th>
<th>Section</th>
</tr>
</thead>

<tbody>
<tr v-for="(s,index) in studentList" :key="s.id">
<td>{{ index+1 }}</td>
<td>{{ s.id }}</td>
<td>{{ s.name }}</td>
<td>{{ s.sec }}</td>
</tr>
</tbody>

</table>

</div>


<!-- PAGE DEV -->

<div v-if="page=='dev'" class="card">

  <h3>ผู้พัฒนา</h3>

  <p><b>Wireless Section 3</b></p>

  <p>Group 3 · CP422012 · Khon Kaen University</p>

</div>


<!-- PAGE QR -->

<div v-if="page=='qr'" class="card">

<h3>สร้าง QR Code เช็คชื่อ</h3>

<div class="controls">

<select v-model="qrRoom">
<option disabled value="">เลือกห้อง</option>
<option>9524</option>
<option>9525</option>
</select>

<input type="date" v-model="qrDate">

<select v-model="qrSubject">
<option disabled value="">เลือกรหัสวิชา</option>
<option value="00422012">00422012</option>

</select>

<button @click="generateQR">สร้าง QR</button>

</div>

<!-- QR CODE -->

<div v-if="qrLink" style="margin-top:20px">

<qrcode-vue :value="qrLink" :size="220"></qrcode-vue>

<p style="margin-top:10px">
<a :href="qrLink" target="_blank" rel="noopener">{{ qrLink }}</a>
</p>

</div>

</div>


</div>

</div>

</template>



<script>
import Checkin from "./checkin.vue"

import { readAttendance, demo } from "./firebase"

import * as XLSX from "xlsx"
import { saveAs } from "file-saver"

import jsPDF from "jspdf"
import autoTable from "jspdf-autotable"

import QrcodeVue from "qrcode.vue"

import "./assets/font/THSarabunNew-normal.js"

export default{

components:{
QrcodeVue,
Checkin
},

data(){
return{

page:"check",
demo, isCheckin:false,
selectedRoom:"",
selectedDate:"",

startHour:"08",
startMinute:"00",

endHour:"09",
endMinute:"00",

studentList:[
{ id:"9000000001", name:"นักศึกษาตัวอย่าง 1", sec:"A6702" },
{ id:"9000000002", name:"นักศึกษาตัวอย่าง 2", sec:"A6702" },
{ id:"9000000003", name:"นักศึกษาตัวอย่าง 3", sec:"A6703" },
{ id:"9000000004", name:"นักศึกษาตัวอย่าง 4", sec:"A6703" }
],
students:[],
loaded:false,

qrRoom:"",
qrDate:"",
qrSubject:"",
qrLink:"",

weeks:[
"2026-01-29",
"2026-02-05",
"2026-02-12",
"2026-02-19",
"2026-02-26",
"2026-03-05",
"2026-03-12",
"2026-03-19",
"2026-03-26",
"2026-04-02"
]

}
},

mounted(){

if(window.location.pathname=="/checkin"){
this.isCheckin=true
}

},

computed:{

presentPercent(){

if(this.students.length==0) return 0
let p=this.students.filter(s=>s.status=="On Time").length
return Math.round((p/this.students.length)*100)

},

latePercent(){return 0},
excusedPercent(){return 0},

absentPercent(){

if(this.students.length==0) return 0
let a=this.students.filter(s=>s.status=="Absent").length
return Math.round((a/this.students.length)*100)

}

},

methods:{

formatNumber(num){
return num.toString().padStart(2,"0")
},

timeToMinutes(h,m){
return parseInt(h)*60+parseInt(m)
},

async loadData(){

if(!this.selectedRoom){
alert("เลือกห้อง")
return
}

if(!this.selectedDate){
alert("เลือกวันที่")
return
}

const end=this.timeToMinutes(this.endHour,this.endMinute)

this.students=[]
this.loaded=false

const subject="00422012"
const path=`attendance/${this.selectedDate}/${subject}/${this.selectedRoom}`

const snapshot=await readAttendance(path)

if(snapshot.exists()){

const data=snapshot.val()

for(let id in data){

// หาในรายชื่อนักศึกษา
const student=this.studentList.find(s=>s.id==id)

// ถ้าไม่มีในระบบ ไม่แสดง
if(!student) continue

const t=data[id].time
const p=t.split(":")

const min=parseInt(p[0])*60+parseInt(p[1])

let status=""

if(min<=end) status="On Time"
else status="Absent"

this.students.push({
id:id,
name:student.name,
sec:student.sec,
time:t.substring(0,5),
status:status
})

}

}

this.loaded=true

},

statusClass(s){
if(s=="On Time") return "present"
if(s=="Absent") return "absent"
},

exportExcel(){

const data=this.students.map(s=>({
StudentID:s.id,
Time:s.time,
Status:s.status
}))

const ws=XLSX.utils.json_to_sheet(data)
const wb=XLSX.utils.book_new()

XLSX.utils.book_append_sheet(wb,ws,"Attendance")

const buf=XLSX.write(wb,{bookType:"xlsx",type:"array"})
const blob=new Blob([buf])

saveAs(blob,`attendance_${this.selectedRoom}.xlsx`)

},

exportPDF(){

const doc=new jsPDF()

autoTable(doc,{
head:[["Student ID","Time","Status"]],
body:this.students.map(s=>[s.id,s.time,s.status])
})

doc.save("attendance.pdf")

},

async exportSummaryExcel(){

const subject="00422012"
let weekData={}

for(let date of this.weeks){

const path=`attendance/${date}/${subject}`
const snapshot=await readAttendance(path)

if(snapshot.exists()){
weekData[date]=snapshot.val()
}else{
weekData[date]={}
}

}

let result=[]

for(let student of this.studentList){

let row={
StudentID:student.id,
Name:student.name,
Section:student.sec
}

let total=0
let weekIndex=1

for(let date of this.weeks){

let present=false
const rooms=weekData[date]

for(let room in rooms){

if(rooms[room][student.id]){
present=true
break
}

}

row["W"+weekIndex]=present?1:0

if(present) total++
weekIndex++

}

row["Total"]=total
result.push(row)

}

const ws = XLSX.utils.json_to_sheet(result)

const wb = XLSX.utils.book_new()
XLSX.utils.book_append_sheet(wb, ws, "Summary")

const wbout = XLSX.write(wb, {
  bookType: "xlsx",
  type: "array",
  compression: true
})

const blob = new Blob([wbout], {
  type: "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet;charset=UTF-8"
})

saveAs(blob, "attendance_summary.xlsx")

},

async exportSummaryPDF(){

const subject="00422012"
let weekData={}

for(let date of this.weeks){

const path=`attendance/${date}/${subject}`
const snapshot=await readAttendance(path)

if(snapshot.exists()){
weekData[date]=snapshot.val()
}else{
weekData[date]={}
}

}

let body=[]

for(let student of this.studentList){

let row=[
student.id,
student.name,
student.sec
]

let total=0

for(let date of this.weeks){

let present=false
const rooms=weekData[date]

for(let room in rooms){

if(rooms[room][student.id]){
present=true
break
}

}

row.push(present?1:0)

if(present) total++

}

row.push(total)
body.push(row)

}

const doc=new jsPDF("landscape")

// ⭐ เพิ่มตรงนี้
doc.addFont("THSarabunNew-normal.ttf","THSarabunNew","normal")
doc.setFont("THSarabunNew","normal")
doc.setFontSize(14)

let head=[["StudentID","Name","Section"]]

for(let i=1;i<=this.weeks.length;i++){
head[0].push("W"+i)
}

head[0].push("Total")

autoTable(doc,{
head:head,
body:body,
styles:{
font:"THSarabunNew",
fontSize:10
}
})

doc.save("attendance_fullterm.pdf")

},

generateQR(){

if(!this.qrRoom || !this.qrDate || !this.qrSubject){
alert("กรอกข้อมูลให้ครบ")
return
}

this.qrLink =
window.location.origin + "/checkin?room=" +
this.qrRoom +
"&subject=" +
this.qrSubject +
"&date=" +
this.qrDate

}

}

}
</script>



<style>

*{
margin:0;
padding:0;
box-sizing:border-box;
}

body{
font-family:Arial;
background:#f4f6f9;
}

.layout{
display:flex;
min-height:100vh;
width:100%;
}

.sidebar{
width:250px;
background:linear-gradient(#ff8c00,#e65100);
color:white;
padding:25px;
}

.logo{
font-size:26px;
font-weight:bold;
margin-bottom:30px;
}

.menu button{
display:block;
width:100%;
margin-bottom:12px;
padding:12px;
border:none;
background:rgba(255,255,255,0.2);
color:white;
border-radius:6px;
cursor:pointer;
}

.main{
flex:1;
padding:40px;
}

.dashboard{
display:grid;
grid-template-columns:1fr 1fr;
gap:25px;
margin-bottom:25px;
}

.card{
background:white;
padding:25px;
border-radius:12px;
box-shadow:0 3px 12px rgba(0,0,0,0.08);
}

.summary{
display:flex;
justify-content:space-around;
margin-top:20px;
}

.circle{
width:90px;
height:90px;
border-radius:50%;
display:flex;
flex-direction:column;
align-items:center;
justify-content:center;
font-weight:bold;
}

.circle span{
font-size:12px;
}

.green{background:#d4edda;color:#2e7d32}
.orange{background:#fff3cd;color:#f57c00}
.gray{background:#e2e3e5;color:#555}
.red{background:#f8d7da;color:#c62828}

.controls{
margin-bottom:15px;
display:flex;
gap:8px;
align-items:center;
}

table{
width:100%;
border-collapse:collapse;
margin-top:10px;
}

th,td{
padding:12px;
border-bottom:1px solid #eee;
}

.present{
color:green;
font-weight:bold;
}

.absent{
color:red;
font-weight:bold;
}

button{
margin:4px;
padding:8px 14px;
border:none;
background:#ff7a00;
color:white;
border-radius:6px;
cursor:pointer;
}

</style>