// Authoring only. Scan the original fictional cast on disk, never a camera.
// Run from the project root with @mediapipe/tasks-vision 0.10.35 and
// playwright-core 1.66.0. The landmark model stays in Saved/Authoring.
import { createRequire } from 'node:module'
const require = createRequire(import.meta.url)
const { chromium } = require('playwright-core')
import { createHash } from 'node:crypto'
import { existsSync, readFileSync, writeFileSync, mkdirSync } from 'node:fs'
const { FaceLandmarker: M } = require('@mediapipe/tasks-vision')
import { dirname, join } from 'node:path'
const vision = dirname(require.resolve('@mediapipe/tasks-vision'))
import assert from 'node:assert/strict'
const model = 'Saved/Authoring/face_landmarker.task'
mkdirSync('Saved/Authoring', { recursive: true })
mkdirSync('Resources/Cast', { recursive: true })
if (!existsSync(model)) {
  const r = await fetch(
    'https://storage.googleapis.com/mediapipe-models/face_landmarker/face_landmarker/float16/1/face_landmarker.task',
  )
  assert(r.ok)
  writeFileSync(model, new Uint8Array(await r.arrayBuffer()), { flag: 'wx' })
}
assert.equal(
  createHash('sha256').update(readFileSync(model)).digest('hex'),
  '64184e229b263107bc2b804c6625db1341ff2bb731874b0bcc2fe6544e0bc9ff',
)
const files = [
  ['Neighbours', 4, 5, [2, 5, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24]],
  ['Sitters', 3, 3, [3, 4, 6, 23, 25, 27, 26, 0, 1]],
  ['Principals', 2, 1, [27, 25]],
]
const browser = await chromium.launch({
  ...(process.env.CHROME_PATH ? {executablePath: process.env.CHROME_PATH} : {channel: 'chrome'}),
})
const faces = {}
try {
  const page = await browser.newPage()
  await page.route('**/*', (r) => {
    const path = new URL(r.request().url()).pathname
    if (path === '/')
      return r.fulfill({ contentType: 'text/html', body: '<!doctype html><meta charset="utf-8">' })
    if (path === '/face.task') return r.fulfill({ path: model })
    if (files.some(([name]) => path === '/' + name + '.png')) return r.fulfill({ path: 'Art' + path })
    if (/^\/(vision_bundle\.mjs|wasm\/vision_wasm_\w+\.(js|wasm))$/.test(path))
      return r.fulfill({ path: join(vision, path) })
    return r.abort()
  })
  await page.goto('http://127.0.0.1:4174/')
  await page.evaluate(async () => {
    const { FilesetResolver, FaceLandmarker } = await import('/vision_bundle.mjs')
    window.rig = await FaceLandmarker.createFromOptions(await FilesetResolver.forVisionTasks('/wasm'), {
      baseOptions: { modelAssetPath: '/face.task', delegate: 'CPU' },
      runningMode: 'IMAGE',
      numFaces: 1,
      minFaceDetectionConfidence: 0.12,
      minFacePresenceConfidence: 0.18,
    })
  })
  for (const [name, nx, ny, ids] of files) {
    const points = await page.evaluate(
      async ({ name, nx, ny, ids }) => {
        const atlas = new Image()
        atlas.src = '/' + name + '.png'
        await atlas.decode()
        const W = atlas.width / nx,
          H = atlas.height / ny
        const result = []
        const canvas = document.createElement('canvas')
        canvas.width = canvas.height = 512
        const c = canvas.getContext('2d', { willReadFrequently: true })
        for (let i = 0; i < ids.length; i++) {
          const left = (i % nx) * W,
            top = Math.floor(i / nx) * H
          const variants = [1.24, 1, 1.44, 0.88]
          let capture = null
          for (const zoom of variants) {
            const size = zoom * H
            const x = left + (W - size) / 2,
              y = top + (H - size) * .5
            c.fillStyle = '#706360'
            c.fillRect(0, 0, 512, 512)
            c.drawImage(
              atlas,
              left,
              top,
              W,
              H,
              (512 * (left - x)) / size,
              (512 * (top - y)) / size,
              (512 * W) / size,
              (512 * H) / size,
            )
            const p = window.rig.detect(canvas).faceLandmarks[0]
            if (!p) continue
            const face = p.map((q) => [
              (x + q.x * size) / atlas.width,
              (y + q.y * size) / atlas.height,
              (q.z * size) / atlas.width,
            ])
            const height = (face[152][1] - face[10][1]) * ny
            if (height < 0.48 || height > 1.13) continue
            capture = face.flat().map((v) => Math.round(v * 65535))
            break
          }
          result.push(capture)
        }
        return result
      },
      { name, nx, ny, ids },
    )
    console.log(
      name,
      'missed',
      ids.filter((_, j) => !points[j]),
    )
    for (const [j, id] of ids.entries()) if (points[j]) faces[id] = [name, points[j]]
  }
  await page.evaluate(() => window.rig.close())
} finally {
  await browser.close()
}
const topology = M.FACE_LANDMARKS_TESSELATION.map((e) => e.start)
for (let j = 0; j < topology.length; j += 3)
  for (let i = 0; i < 3; i++)
    assert.equal(M.FACE_LANDMARKS_TESSELATION[j + i].end, topology[j + ((i + 1) % 3)])
const oval = M.FACE_LANDMARKS_FACE_OVAL.map((e) => e.start)
assert.equal(Object.keys(faces).length, 28)
assert.equal(faces[25][0], 'Principals')
assert.equal(faces[27][0], 'Principals')
writeFileSync(
  'Resources/Cast/Residents.json',
  JSON.stringify({
    source:
      'Fitted for Veyrsoll. Topology adapted from MediaPipe Tasks Vision by The MediaPipe Authors. See media-license.txt',
    topology,
    oval,
    faces,
  }) + '\n',
)
console.log('3D fits', Object.keys(faces).length)
