import React from 'react';
import { Outlet } from 'react-router-dom';

export default function DoctorDashboard({ doctorId }) {
  return (
    <div className="dashboard-container center-screen rtl-right position-relative" style={{ direction: 'rtl', padding: '20px', minHeight: '100vh' }}>
      <div style={{ paddingTop: '70px' }}>
        <h2>ברוך הבא, רופא : {doctorId}</h2>
        <hr className="my-4" />
        <div className="outlet-container">
          <Outlet /> 
        </div>
      </div>
    </div>
  );
}

