<template>

<div class="checkin">

<h2>Student Check-in</h2>
<p v-if="demo">โหมดทดลอง ใช้รหัส 9000000001 ถึง 9000000004 ในเบราว์เซอร์เดียวกัน</p>

<input v-model="studentID" placeholder="Student ID">

<button @click="checkin">
Check In
</button>

<p v-if="success">เช็คชื่อสำเร็จ</p>

</div>

</template>


<script>


import { writeAttendance, demo } from "./firebase"

export default{

data(){
return{
demo, studentID:"",
room:"",
subject:"",
date:"",
success:false
}
},

mounted(){

const url = new URL(window.location.href)

this.room = url.searchParams.get("room")
this.subject = url.searchParams.get("subject")
this.date = url.searchParams.get("date")

},

methods:{

async checkin(){

if(!this.studentID){
alert("กรอกรหัสนักศึกษา")
return
}

const now = new Date()

const time =
now.getHours().toString().padStart(2,"0")+":"+
now.getMinutes().toString().padStart(2,"0")+":"+
now.getSeconds().toString().padStart(2,"0")

const path =
`attendance/${this.date}/${this.subject}/${this.room}/${this.studentID}`

this.success=false
try {
await writeAttendance(path,{
time:time
})

this.success=true
} catch (error) { alert(error.message) }

}

}

}

</script>