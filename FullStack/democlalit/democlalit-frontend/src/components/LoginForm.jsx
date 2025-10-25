import React, { useState } from 'react';
import { loginClient, loginAdmin, loginDoctor } from '../services/authService';

export default function LoginForm({ onLoginSuccess }) {
  const [username, setUsername] = useState('');
  const [password, setPassword] = useState('');
  const [message, setMessage] = useState('');
  const [userType, setUserType] = useState('client');

  const handleLogin = async (e) => {
    e.preventDefault();
    setMessage('');

    try {
      let loggedInUserData; 
      if (userType === 'client') {
        loggedInUserData = await loginClient(username, password);
        setMessage(`התחברות לקוח הצליחה! ברוך הבא, ${loggedInUserData.name || 'לקוח'}. ID: ${loggedInUserData.id}`);
        console.log('Client logged in:', loggedInUserData);
      } else if (userType === 'admin') {
        loggedInUserData = await loginAdmin(username, password);
        setMessage(`התחברות מנהל הצליחה: ${loggedInUserData}`);
        console.log('Admin logged in:', loggedInUserData);
        loggedInUserData = { id: 'admin', name: 'מנהל' }; 
      } else if (userType === 'doctor') {
        loggedInUserData = await loginDoctor(username, password);
        setMessage(`התחברות רופא הצליחה! ברוך הבא, ${loggedInUserData.name || 'רופא'}. ID: ${loggedInUserData.id}`);
        console.log('Doctor logged in:', loggedInUserData);
      }

      if (onLoginSuccess) {
        onLoginSuccess(userType, loggedInUserData);
      }

    } catch (error) {
      setMessage(`שגיאת התחברות: ${error.message}`);
      console.error('Login error:', error);
    }
  };

  return (
    <div
      className="d-flex align-items-center justify-content-center bg-info-subtle rtl-right"
      style={{ direction: 'rtl', minHeight: '100vh', width: '100vw', margin: 0, padding: 0 }}
    >
      <div className="shadow p-4 rounded-4 border border-info-subtle bg-white w-100" style={{ maxWidth: 420, margin: '40px 0' }}>
        <div className="w-100 text-center mb-4">
          <span className="d-inline-flex align-items-center justify-content-center bg-info bg-opacity-25 rounded-circle mb-2" style={{ width: 56, height: 56 }}>
            <svg xmlns="http://www.w3.org/2000/svg" width="32" height="32" className="text-info" fill="currentColor" viewBox="0 0 24 24"><path d="M12 2C6.477 2 2 6.477 2 12c0 5.523 4.477 10 10 10s10-4.477 10-10c0-5.523-4.477-10-10-10zm0 2c4.411 0 8 3.589 8 8 0 1.657-.504 3.197-1.36 4.47-.34-.22-.73-.37-1.16-.44l-2.13-.34c-.44-.07-.87.07-1.17.37l-.97.97c-1.17-.39-2.13-1.35-2.52-2.52l.97-.97c.3-.3.44-.73.37-1.17l-.34-2.13c-.07-.43-.22-.82-.44-1.16C8.197 4.504 9.743 4 12 4zm0 16c-1.657 0-3.197-.504-4.47-1.36.22-.34.37-.73.44-1.16l.34-2.13c.07-.44-.07-.87-.37-1.17l-.97-.97c.39-1.17 1.35-2.13 2.52-2.52l.97.97c.3.3.73.44 1.17.37l2.13-.34c.43-.07.82-.22 1.16-.44C19.496 15.803 20 17.343 20 20c0 1.657-.504 3.197-1.36 4.47-.34-.22-.73-.37-1.16-.44l-2.13-.34c-.44-.07-.87.07-1.17.37l-.97.97c-1.17-.39-2.13-1.35-2.52-2.52l.97-.97c.3-.3.44-.73.37-1.17l-.34-2.13c-.07-.43-.22-.82-.44-1.16C4.504 15.803 4 14.257 4 12c0-4.411 3.589-8 8-8z"/></svg>
          </span>
          <h2 className="login-title mb-0 mt-2 text-info fw-bold fs-2">מערכת זימון תורים</h2>
        </div>
        <form onSubmit={handleLogin} className="mx-auto" style={{ maxWidth: '350px', width: '100%', direction: 'rtl' }}>
          <div className="mb-3">
            <label htmlFor="username" className="form-label w-100">שם משתמש:</label>
            <input
              type="text"
              id="username"
              placeholder="הכנס שם משתמש"
              value={username}
              onChange={(e) => setUsername(e.target.value)}
              required
              className="form-control bg-info-subtle border-info"
              autoComplete="username"
            />
          </div>
          <div className="mb-3">
            <label htmlFor="password" className="form-label w-100">סיסמה:</label>
            <input
              type="password"
              id="password"
              placeholder="הכנס סיסמה"
              value={password}
              onChange={(e) => setPassword(e.target.value)}
              required
              className="form-control bg-info-subtle border-info"
              autoComplete="current-password"
            />
          </div>
          <div className="mb-4 d-flex justify-content-center gap-3">
            <label className="form-check-label">
              <input
                type="radio"
                value="client"
                checked={userType === 'client'}
                onChange={() => setUserType('client')}
                className="form-check-input ms-1"
              />
              לקוח
            </label>
            <label className="form-check-label">
              <input
                type="radio"
                value="admin"
                checked={userType === 'admin'}
                onChange={() => setUserType('admin')}
                className="form-check-input ms-1"
              />
              מנהל
            </label>
            <label className="form-check-label">
              <input
                type="radio"
                value="doctor"
                checked={userType === 'doctor'}
                onChange={() => setUserType('doctor')}
                className="form-check-input ms-1"
              />
              רופא
            </label>
          </div>
          <button
            type="submit"
            className="btn btn-info w-100 fw-bold fs-5"
          >
            התחבר
          </button>
          {message && (
            <p className={`mt-4 p-2 rounded ${message.includes('הצליחה') ? 'bg-success-subtle text-success border border-success' : 'bg-danger-subtle text-danger border border-danger'}`}>
              {message}
            </p>
          )}
        </form>
      </div>
    </div>
  );
}