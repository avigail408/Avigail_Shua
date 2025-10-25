import React from 'react';
import { Link, Outlet } from 'react-router-dom';

export default function ClientDashboard({ customerId }) {
  return (
    <div className="dashboard-container rtl-right position-relative" style={{ direction: 'rtl', padding: '20px', minHeight: '100vh' }}>
      <div style={{ paddingTop: '70px', direction: 'rtl', textAlign: 'right' }}>
        <h2>ברוך הבא לקוח מספר: {customerId}</h2>
        <nav className="dashboard-nav d-flex justify-content-center gap-3 mt-4" style={{ direction: 'rtl' }}>
          <Link to={`/client/${customerId}/search-doctors`} className="btn btn-primary dashboard-link">חיפוש רופאים</Link>
          <Link to={`/client/${customerId}/book-appointment`} className="btn btn-primary dashboard-link">קביעת תור חדש</Link>
          <Link to={`/client/${customerId}/my-appointments`} className="btn btn-primary dashboard-link">התורים שלי</Link>
        </nav>
        <hr className="my-4" />
        <div className="outlet-container" style={{ direction: 'rtl', textAlign: 'right' }}>
          <Outlet />
        </div>
      </div>
    </div>
  );
}