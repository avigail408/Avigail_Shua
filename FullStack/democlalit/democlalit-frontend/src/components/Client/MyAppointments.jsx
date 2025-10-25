import React, { useState, useEffect, useCallback } from 'react';
import { getAllMeetsForCustomer, cancelAppointment } from '../../services/clientService';

export default function MyAppointments({ customerId }) {
    const [meets, setMeets] = useState([]);
    const [message, setMessage] = useState('');

    const fetchMeets = useCallback(async () => {
        try {
            const data = await getAllMeetsForCustomer(customerId);
            setMeets(data);
            if (data.length === 0) {
                setMessage('אין לך תורים קבועים.');
            } else {
                setMessage('');
            }
        } catch (error) {
            setMessage(`שגיאה בטעינת התורים: ${error.response && error.response.data && error.response.data.message ? error.response.data.message : error.message}`);
            console.error('Error fetching client meets:', error);
            setMeets([]);
        }
    }, [customerId]);

    useEffect(() => {
        if (customerId) {
            fetchMeets();
        } else {
            setMessage('מזהה לקוח אינו זמין. לא ניתן לטעון תורים.');
        }
    }, [customerId, fetchMeets]);

    const handleCancel = async (meetId) => {
        if (window.confirm('האם אתה בטוח שברצונך לבטל תור זה?')) {
            try {
                await cancelAppointment(meetId, parseInt(customerId));
                setMessage('התור בוטל בהצלחה!');
                fetchMeets();
            } catch (error) {
                setMessage(`שגיאה בביטול תור: ${error.response && error.response.data && error.response.data.message ? error.response.data.message : error.message}`);
                console.error('Error cancelling appointment:', error);
            }
        }
    };

    return (
        <div className="list-container rtl-right" style={{ padding: '20px' }}>
            <h3 className="text-center">התורים שלי</h3>
            {message && (
                <p className={`mt-4 p-2 rounded text-end ${message.includes('הצליחה') ? 'bg-success-subtle text-success border border-success' : 'bg-danger-subtle text-danger border border-danger'}`}>
                    {message}
                </p>
            )}
            {meets.length === 0 && !message.includes('שגיאה') && !message.includes('אין לך תורים קבועים') ? (
                <p className="text-end">טוען תורים...</p>
            ) : (
                meets.length > 0 ? (
                    <table className="table table-bordered table-hover text-end">
                        <thead className="table-light">
                            <tr>
                                <th>ID תור</th>
                                <th>רופא</th>
                                <th>תאריך ושעה</th>
                                <th>פעולות</th>
                            </tr>
                        </thead>
                        <tbody>
                            {meets.map((meet) => (
                                <tr key={meet.id}>
                                    <td>{meet.id}</td>
                                    <td>
                                        {meet.doctor ? `${meet.doctor.name} (${meet.doctor.doctorType})` : 'רופא לא זמין'}
                                    </td>
                                    <td>
                                        {meet.dateAndTime
                                            ? new Date(meet.dateAndTime).toLocaleString('he-IL', {
                                                year: 'numeric',
                                                month: '2-digit',
                                                day: '2-digit',
                                                hour: '2-digit',
                                                minute: '2-digit',
                                                hour12: false
                                            })
                                            : 'תאריך לא זמין'}
                                    </td>
                                    <td>
                                        <button
                                            onClick={() => handleCancel(meet.id)}
                                            className="btn btn-danger action-button"
                                        >
                                            בטל תור
                                        </button>
                                    </td>
                                </tr>
                            ))}
                        </tbody>
                    </table>
                ) : (
                    <p className="text-end">אין לך תורים קבועים.</p>
                )
            )}
        </div>
    );
}