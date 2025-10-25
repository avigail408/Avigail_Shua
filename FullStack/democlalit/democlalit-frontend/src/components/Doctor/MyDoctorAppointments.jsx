import React, { useState, useEffect, useCallback } from 'react';
import { getAllMeetsForDoctor, cancelMeet } from '../../services/doctorService';

export default function MyDoctorAppointments({ doctorId }) {
  const [meets, setMeets] = useState([]);
  const [message, setMessage] = useState('');

  const fetchMeets = useCallback(async () => {
    try {
      const data = await getAllMeetsForDoctor(doctorId);
      setMeets(data);
    } catch (error) {
      setMessage(`שגיאה בטעינת התורים: ${error.message || 'שגיאה לא ידועה'}`);
      console.error('Error fetching doctor meets:', error);
    }
  }, [doctorId]);

  useEffect(() => {
    if (doctorId) {
      fetchMeets();
    }
  }, [doctorId, fetchMeets]);

  const handleCancel = async (meetId) => {
    if (window.confirm('האם אתה בטוח שברצונך לבטל תור זה?')) {
      try {
        await cancelMeet(meetId, doctorId); 
        setMessage('התור בוטל בהצלחה!'); 
        fetchMeets(); 
      } catch (error) {
        setMessage(`שגיאה בביטול תור: ${error.message || 'שגיאה לא ידועה'}`);
        console.error('Error cancelling meet:', error);
      }
    }
  };

  return (
    <div className="list-container" style={{ paddingTop: '70px' }}>
      <h3>התורים שלי (רופא)</h3>
      {message && <p className="message">{message}</p>}
      {meets.length === 0 ? (
        <p>אין לך תורים קבועים.</p>
      ) : (
        <table className="appointments-table table table-bordered table-hover text-end">
          <thead className="table-light">
            <tr>
              <th>ID תור</th>
              <th>לקוח</th>
              <th>תאריך ושעה</th>
              <th>פעולות</th>
            </tr>
          </thead>
          <tbody>
            {meets.map((meet) => (
              <tr key={meet.id}>
                <td>{meet.id}</td>
                <td>{meet.customer?.name || 'לקוח לא ידוע'}</td>
                <td>{meet.dateAndTime ? new Date(meet.dateAndTime).toLocaleString('he-IL') : 'תאריך לא זמין'}</td>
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
      )}
    </div>
  );
}

