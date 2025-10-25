import React from 'react';
import { Link } from 'react-router-dom';

export default function AdminDashboard() {
  return (
    <div className="d-flex align-items-center justify-content-center bg-info-subtle rtl-right" style={{ minHeight: '100vh', width: '100vw', margin: 0, padding: 0 }}>
      <div className="shadow p-4 rounded-4 border border-info-subtle bg-white w-100" style={{ maxWidth: 420, margin: '40px 0' }}>
        <div className="w-100 text-center mb-4">
          <h2 className="login-title mb-0 mt-2 text-info fw-bold fs-2">ברוך הבא, מנהל המערכת!</h2>
          <p className="text-secondary">בחר פעולה לניהול המערכת:</p>
        </div>
        <nav className="dashboard-nav d-flex justify-content-center gap-3 mt-4">
          <Link to="/admin/customers" className="btn btn-info dashboard-link fw-bold">ניהול לקוחות</Link>
          <Link to="/admin/doctors" className="btn btn-info dashboard-link fw-bold">ניהול רופאים</Link>
        </nav>
      </div>
    </div>
  );
}