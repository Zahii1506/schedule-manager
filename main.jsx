import { StrictMode } from 'react'
import { createRoot } from 'react-dom/client'
import './index.css'
import ScheduleApp from './ScheduleApp.jsx'

createRoot(document.getElementById('root')).render(
  <StrictMode>
    <ScheduleApp />
  </StrictMode>,
)
