import React, { useState, useEffect } from 'react';
import { getAllDoctors } from '../../services/adminService';
import { bookAppointment } from '../../services/clientService';

export default function BookAppointmentForm({ customerId }) {
    const [doctors, setDoctors] = useState([]);
    const [selectedDoctorId, setSelectedDoctorId] = useState('');
    const [selectedDateTime, setSelectedDateTime] = useState('');
    const [message, setMessage] = useState('');

    useEffect(() => {
        const fetchDoctors = async () => {
            try {
                const data = await getAllDoctors();
                setDoctors(data);
            } catch (error) {
                setMessage(`שגיאה בטעינת רשימת רופאים: ${error.message}`);
                console.error('Error fetching doctors for booking:', error);
            }
        };
        fetchDoctors();
    }, []);

    const handleSubmit = async (e) => {
        e.preventDefault();
        setMessage('');
        if (!selectedDoctorId || !selectedDateTime) {
            setMessage('אנא בחר רופא ותאריך/שעה.');
            return;
        }

        try {
            const dateTimeToSend = selectedDateTime + ':00';
            const result = await bookAppointment(parseInt(customerId), parseInt(selectedDoctorId), dateTimeToSend);
            setMessage(`התור נקבע בהצלחה! ${result && result.message ? result.message : ''}`);
            setSelectedDoctorId('');
            setSelectedDateTime('');
        } catch (error) {
            setMessage(`שגיאה בקביעת תור: ${error.response && error.response.data && error.response.data.message ? error.response.data.message : error.message}`);
            console.error('Error booking appointment:', error);
        }
    };

    return (
        <div className="d-flex align-items-center justify-content-center bg-info-subtle rtl-right" style={{ minHeight: '100vh', width: '100vw', margin: 0, padding: 0 }}>
            <div className="shadow p-4 rounded-4 border border-info-subtle bg-white w-100" style={{ maxWidth: 420, margin: '40px 0' }}>
                <div className="w-100 text-center mb-4">
                    <h3 className="login-title mb-0 mt-2 text-info fw-bold fs-2">קביעת תור חדש</h3>
                </div>
                {message && (
                    <p className={`mt-4 p-2 rounded ${message.includes('הצליחה') ? 'bg-success-subtle text-success border border-success' : 'bg-danger-subtle text-danger border border-danger'}`}>
                        {message}
                    </p>
                )}
                <form onSubmit={handleSubmit} className="mx-auto" style={{ maxWidth: '350px', width: '100%' }}>
                    <div className="mb-3">
                        <label htmlFor="doctor" className="form-label w-100">בחר רופא:</label>
                        <select
                            id="doctor"
                            value={selectedDoctorId}
                            onChange={(e) => setSelectedDoctorId(e.target.value)}
                            required
                            className="form-select bg-info-subtle border-info"
                        >
                            <option value="">בחר רופא</option>
                            {doctors.map((doctor) => (
                                <option key={doctor.id} value={doctor.id}>
                                    {doctor.name} ({doctor.doctorType})
                                </option>
                            ))}
                        </select>
                    </div>
                    <div className="mb-3">
                        <label htmlFor="dateTime" className="form-label w-100">תאריך ושעה:</label>
                        <input
                            type="datetime-local"
                            id="dateTime"
                            value={selectedDateTime}
                            onChange={(e) => setSelectedDateTime(e.target.value)}
                            required
                            className="form-control bg-info-subtle border-info"
                        />
                    </div>
                    <button type="submit" className="btn btn-info w-100 fw-bold fs-5">קבע תור</button>
                </form>
            </div>
        </div>
    );
}