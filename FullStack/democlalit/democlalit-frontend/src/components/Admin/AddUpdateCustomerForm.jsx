import React, { useState, useEffect } from 'react';
import { useParams, useNavigate } from 'react-router-dom';
import { addCustomer, updateCustomer, getCustomerById } from '../../services/adminService';

export default function AddUpdateCustomerForm() {
  const { id } = useParams();
  const navigate = useNavigate();
  const [customer, setCustomer] = useState({
    name: '',
    date: '',
    gender: '',
    credentional: {
      username: '',
      password: ''
    }
  });
  const [message, setMessage] = useState('');
  const isEditing = id !== undefined;

  useEffect(() => {
    if (isEditing) {
      const fetchCustomer = async () => {
        try {
          const fetchedCustomer = await getCustomerById(parseInt(id));
          const formattedDate = fetchedCustomer.date ? new Date(fetchedCustomer.date).toISOString().split('T')[0] : '';
          setCustomer({
            ...fetchedCustomer,
            date: formattedDate, 
            credentional: fetchedCustomer.credentional || { username: '', password: '' }
          });
        } catch (error) {
          setMessage(`שגיאה בטעינת פרטי לקוח: ${error.message}`);
          console.error('Error fetching customer for edit:', error);
        }
      };
      fetchCustomer();
    }
  }, [id, isEditing]);

  const handleChange = (e) => {
    const { name, value } = e.target;
    if (name === 'username' || name === 'password') {
      setCustomer((prevCustomer) => ({
        ...prevCustomer,
        credentional: {
          ...prevCustomer.credentional,
          [name]: value
        }
      }));
    } else {
      setCustomer((prevCustomer) => ({
        ...prevCustomer,
        [name]: value
      }));
    }
  };

  const handleSubmit = async (e) => {
    e.preventDefault();
    setMessage('');

    try {
      if (isEditing) {
        await updateCustomer(parseInt(id), customer);
        setMessage('לקוח עודכן בהצלחה!');
      } else {
        await addCustomer(customer);
        setMessage('לקוח נוסף בהצלחה!');
        setCustomer({
          name: '',
          date: '',
          gender: '',
          credentional: { username: '', password: '' }
        });
      }
      setTimeout(() => navigate('/admin/customers'), 2000);
    } catch (error) {
      setMessage(`שגיאה: ${error.message}`);
      console.error('Error saving customer:', error);
    }
  };

  return (
    <div className="d-flex align-items-center justify-content-center bg-info-subtle rtl-right" style={{ minHeight: '100vh', width: '100vw', margin: 0, padding: 0 }}>
      <div className="shadow p-4 rounded-4 border border-info-subtle bg-white w-100" style={{ maxWidth: 420, margin: '40px 0' }}>
        <div className="w-100 text-center mb-4">
          <h2 className="login-title mb-0 mt-2 text-info fw-bold fs-2">{isEditing ? 'עדכון לקוח' : 'הוספת לקוח חדש'}</h2>
        </div>
        {message && <p className={`mt-4 p-2 rounded ${message.includes('הצליחה') ? 'bg-success-subtle text-success border border-success' : 'bg-danger-subtle text-danger border border-danger'}`}>{message}</p>}
        <form onSubmit={handleSubmit} className="mx-auto" style={{ maxWidth: '350px', width: '100%', direction: 'rtl' }}>
          <div className="mb-3">
            <label htmlFor="name" className="form-label w-100">שם:</label>
            <input
              type="text"
              id="name"
              name="name"
              value={customer.name}
              onChange={handleChange}
              required
              className="form-control bg-info-subtle border-info"
            />
          </div>
          <div className="mb-3">
            <label htmlFor="date" className="form-label w-100">תאריך לידה:</label>
            <input
              type="date"
              id="date"
              name="date"
              value={customer.date}
              onChange={handleChange}
              required
              className="form-control bg-info-subtle border-info"
            />
          </div>
          <div className="mb-3">
            <label htmlFor="username" className="form-label w-100">שם משתמש:</label>
            <input
              type="text"
              id="username"
              name="username"
              value={customer.credentional.username}
              onChange={handleChange}
              required
              className="form-control bg-info-subtle border-info"
            />
          </div>
          <div className="mb-3">
            <label htmlFor="password" className="form-label w-100">סיסמה:</label>
            <input
              type="password"
              id="password"
              name="password"
              value={customer.credentional.password}
              onChange={handleChange}
              required={!isEditing}
              className="form-control bg-info-subtle border-info"
            />
          </div>
          <div className="mb-3">
            <label htmlFor="gender" className="form-label w-100">מגדר:</label>
            <select
              id="gender"
              name="gender"
              value={customer.gender}
              onChange={handleChange}
              required
              className="form-select bg-info-subtle border-info"
            >
              <option value="">בחר מגדר</option>
              <option value="MALE">זכר</option>
              <option value="FEMALE">נקבה</option>
            </select>
          </div>
          <button type="submit" className="btn btn-info w-100 fw-bold fs-5">
            {isEditing ? 'עדכן לקוח' : 'הוסף לקוח'}
          </button>
        </form>
      </div>
    </div>
  );
}