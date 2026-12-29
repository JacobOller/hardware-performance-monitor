// File to handle the usage chart display page.

import { useState } from "react";
import { useEffect } from "react";
import { getJson, withQuery } from "../api/client.js";
import { useAuth } from "../auth/useAuth.js";
import { Area, XAxis, YAxis, CartesianGrid, AreaChart, Legend, } from 'recharts';

export default function UsageChartPage() {
    const [deviceInput, setDeviceInput] = useState('')
    const [deviceName, setDeviceName] = useState('')
    const [minutes, setMinutes] = useState(1)
    const [readings, setReadings] = useState([])
    const [now, setNow] = useState(() => Date.now())
    const [error, setError] = useState(null)
    const { username, logout } = useAuth()

    useEffect(() => {
        if (!deviceName) return

        async function fetchUsage() {
            try {
                const data = await getJson(
                withQuery('/api/read-usage', {username, device_name: deviceName, minutes })
                )
                // map the timestamp to the usages.
                setReadings(data.map((r) => ({
                    ...r,
                    time: new Date(r.time_stamp.replace(' ', 'T')).getTime(),
                })))
                setError(null)
            } catch (err) {
                setError(err.message)
            }
            setNow(Date.now())
        }

        fetchUsage() // Initial fetch, right away
        const id = setInterval(fetchUsage, 1000) // Fetch every 2 seconds
        return () => clearInterval(id)
    }, [username, deviceName, minutes])

    // Show sets deviceName, which starts the polling in the effect above.
    function handleShow(e) {
        e.preventDefault()
        setDeviceName(deviceInput.trim())
    }

    function minutesToMilliSeconds(minutes) {
        return (minutes * 60 * 1000)
    }
    return (
        <section className="menu-screen">
            <h2>Usage Chart Display</h2>
            <form className="menu-form" onSubmit={handleShow}>
                <div className="form-field">
                    <label htmlFor="usage-dev-name">Device name</label>
                    <input
                        id="usage-dev-name"
                        name="device_name"
                        value={deviceInput}
                        onChange={(e) => setDeviceInput(e.target.value)}
                    />
                </div>
                <button type="submit" className="counter">Show</button>
            </form>

            <AreaChart style={{ width: '100%', aspectRatio: 1.618, maxWidth: 600 }} responsive data={readings}>
                <CartesianGrid />
                <Area
                    dataKey="cpu_percent"
                    dot={false}
                    isAnimationActive={false}
                />
                <XAxis
                    hide
                    type="number"
                    domain={[now - minutesToMilliSeconds(minutes), now]}
                    dataKey="time"  
                />
                <YAxis domain={[0, 100]}/>
                <Legend />
            </AreaChart>

            <div style={{ display: 'flex', justifyContent: 'space-between', maxWidth: 600 }}>
                <span>{minutes * 60} seconds</span>
            </div>

            {error ? <p className="menu-message">{error}</p> : null}
            <p className="menu-message">CPU: {readings.at(-1)?.cpu_percent ?? '--'}%</p>
        </section>
    )
}
