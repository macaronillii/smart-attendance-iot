import { initializeApp } from 'firebase/app'
import { getDatabase, get, set, ref } from 'firebase/database'
import { readDemo, writeDemo } from './demo.js'

const env = import.meta.env
export const demo = env.VITE_USE_FIREBASE !== 'true'
const db = demo ? null : getDatabase(initializeApp({
  apiKey: env.VITE_FIREBASE_API_KEY,
  authDomain: env.VITE_FIREBASE_AUTH_DOMAIN,
  databaseURL: env.VITE_FIREBASE_DATABASE_URL,
  projectId: env.VITE_FIREBASE_PROJECT_ID
}))

export async function readAttendance(path) {
  if (!demo) return get(ref(db, path))
  const data = readDemo(localStorage, path)
  return { exists: () => data != null, val: () => data }
}

export async function writeAttendance(path, data) {
  if (!demo) return set(ref(db, path), data)
  writeDemo(localStorage, path, data)
}
