import React, { useState, useEffect } from 'react';
import { useNavigate } from 'react-router-dom';
import { getAllCustomers, removeCustomer } from '../../services/adminService';

export default function CustomerList() {
  const [customers, setCustomers] = useState([]);
  const [message, setMessage] = useState('');
  const navigate = useNavigate();

  useEffect(() => {
    fetchCustomers();
  }, []);

  const fetchCustomers = async () => {
    try {
      const data = await getAllCustomers();
      setCustomers(data);
    } catch (error) {
      setMessage(`שגיאה בטעינת לקוחות: ${error.message}`);
      console.error('Error fetching customers:', error);
    }
  };

  const handleDelete = async (id) => {
    if (window.confirm('האם אתה בטוח שברצונך למחוק לקוח זה?')) {
      try {
        await removeCustomer(id);
        setMessage('לקוח נמחק בהצלחה!');
        fetchCustomers(); // רענן את הרשימה
      } catch (error) {
        setMessage(`שגיאה במחיקת לקוח: ${error.message}`);
        console.error('Error deleting customer:', error);
      }
    }
  };

  return (
    <div className="d-flex align-items-center justify-content-center bg-info-subtle rtl-right" style={{ minHeight: '100vh', width: '100vw', margin: 0, padding: 0 }}>
      <div className="shadow p-4 rounded-4 border border-info-subtle bg-white w-100" style={{ maxWidth: 900, margin: '40px 0' }}>
        <div className="w-100 text-center mb-4">
          <h2 className="login-title mb-0 mt-2 text-info fw-bold fs-2">ניהול לקוחות</h2>
        </div>
        <button
          onClick={() => navigate('/admin/customers/add')}
          className="btn btn-info mb-3 fw-bold"
        >
          הוסף לקוח חדש
        </button>
        {message && <p className={`mt-4 p-2 rounded ${message.includes('הצליחה') ? 'bg-success-subtle text-success border border-success' : 'bg-danger-subtle text-danger border border-danger'}`}>{message}</p>}
        <table className="table table-bordered table-hover text-end border-info">
          <thead className="table-info">
            <tr>
              <th>ID</th>
              <th>שם</th>
              <th>שם משתמש</th>
              <th>פעולות</th>
            </tr>
          </thead>
          <tbody>
            {customers.map((customer) => (
              <tr key={customer.id}>
                <td>{customer.id}</td>
                <td>{customer.name}</td>
                <td>{customer.credentional?.username || ''}</td>
                <td>
                  <button
                    onClick={() => navigate(`/admin/customers/edit/${customer.id}`)}
                    className="btn btn-outline-info me-2 action-button fw-bold"
                  >
                    ערוך
                  </button>
                  <button
                    onClick={() => handleDelete(customer.id)}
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