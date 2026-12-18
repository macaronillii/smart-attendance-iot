const key = 'smart-attendance.demo.v1'
const records = storage => JSON.parse(storage.getItem(key) ?? '{}')

export function readDemo(storage, path) {
  const result = {}
  for (const [entry, data] of Object.entries(records(storage))) {
    if (!entry.startsWith(path + '/')) continue
    const parts = entry.slice(path.length + 1).split('/')
    if (!parts.every(p => /^\d+$/.test(p))) continue
    const leaf = parts.pop()
    let node = result
    for (const part of parts) node = (node[part] ??= {})
    node[leaf] = data
  }
  return Object.keys(result).length ? result : null
}

export function writeDemo(storage, path, data) {
  if (!/^attendance\/\d{4}-\d{2}-\d{2}\/00422012\/952[45]\/900000000[1-4]$/.test(path)) {
    throw new Error('เลือกวิชา 00422012 ห้อง 9524 หรือ 9525 และใช้รหัส 9000000001 ถึง 9000000004')
  }
  storage.setItem(key, JSON.stringify({ ...records(storage), [path]: data }))
}
