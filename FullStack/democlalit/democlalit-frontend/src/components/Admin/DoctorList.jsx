import React, { useState, useEffect } from 'react';
import { getAllDoctors, removeDoctor } from '../../services/adminService';

export default function DoctorList() {
  const [doctors, setDoctors] = useState([]);
  const [message, setMessage] = useState('');

  useEffect(() => {
    fetchDoctors();
  }, []);

  const fetchDoctors = async () => {
    try {
      const data = await getAllDoctors();
      setDoctors(data);
    } catch (error) {
      setMessage(`שגיאה בטעינת רופאים: ${error.message}`);
      console.error('Error fetching doctors:', error);
    }
  };

  const handleDelete = async (id) => {
    if (window.confirm('האם אתה בטוח שברצונך למחוק רופא זה?')) {
      try {
        await removeDoctor(id);
        setMessage('רופא נמחק בהצלחה!');
        fetchDoctors(); // רענן את הרשימה
      } catch (error) {
        setMessage(`שגיאה במחיקת רופא: ${error.message}`);
        console.error('Error deleting doctor:', error);
      }
    }
  };

  return (
    <div className="d-flex align-items-center justify-content-center bg-info-subtle rtl-right" style={{ minHeight: '100vh', width: '100vw', margin: 0, padding: 0 }}>
      <div className="shadow p-4 rounded-4 border border-info-subtle bg-white w-100" style={{ maxWidth: 900, margin: '40px 0' }}>
        <div className="w-100 text-center mb-4">
          <h2 className="login-title mb-0 mt-2 text-info fw-bold fs-2">ניהול רופאים</h2>
        </div>
        {message && <p className={`mt-4 p-2 rounded ${message.includes('הצליחה') ? 'bg-success-subtle text-success border border-success' : 'bg-danger-subtle text-danger border border-danger'}`}>{message}</p>}
        <table className="table table-bordered table-hover text-end border-info">
          <thead className="table-info">
            <tr>
              <th>ID</th>
              <th>שם</th>
              <th>סוג</th>
              <th>פעולות</th>
            </tr>
          </thead>
          <tbody>
            {doctors.map((doctor) => (
              <tr key={doctor.id}>
                <td>{doctor.id}</td>
                <td>{doctor.name}</td>
                <td>{doctor.doctorType}</td>
                <td>
                  <button
                    onClick={() => handleDelete(doctor.id)}
                    className="btn btn-danger action-button fw-bold"
                  >
                    מחק
                  </button>
                </td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>
    </div>
  );
}