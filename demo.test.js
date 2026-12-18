import assert from 'node:assert/strict'
import {readDemo,writeDemo} from './src/demo.js'
const map = new Map()
const storage = {getItem:k=>map.get(k),setItem:(k,v)=>map.set(k,v)}
const base = 'attendance/2026-01-29/00422012'
const data = {time:'09:00:00'}
writeDemo(storage,base+'/9524/9000000001',data)
assert.deepEqual(readDemo(storage,base+'/9524')['9000000001'],data)
assert.deepEqual(readDemo(storage,base)['9524']['9000000001'],data)
assert.equal(readDemo(storage,base+'/9525'),null)
assert.throws(()=>writeDemo(storage,base+'/9524/123',data))
