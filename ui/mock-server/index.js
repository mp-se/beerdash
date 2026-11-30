/*
 * BeerDash
 * Copyright (c) 2026 Magnus
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 */
/*
 * Project specific mock server
 */
import process from 'node:process'
import express from 'express'
import cors from 'cors'
import { registerEspFwk } from './espfwk.js'
import { statusData } from './data.js'

const app = express()
const port = 3000

app.use(cors())
app.use(express.json())

registerEspFwk(app)

app.get('/api/refresh', (req, res) => {
  console.log('GET: /api/refresh')
  /*
   * Description:    Schedule an immediate refresh of the e-ink display.
   * Authentication: Required
   * Return:         200 OK, 401 Access Denied
   */
  statusData.display_updated_age = 0
  res.type('application/json')
  res.send({ success: true, message: 'Display refresh scheduled' })
})

// Express 5 passes listen errors (e.g. EADDRINUSE) to this callback
app.listen(port, (err) => {
  if (err) {
    console.error(`BeerDash API simulator failed to start on port ${port}: ${err.message}`)
    process.exit(1)
  }
  console.log(`BeerDash API simulator port http://localhost:${port}/`)
})
