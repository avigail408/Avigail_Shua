import React, { useState, useEffect } from 'react';
import { BrowserRouter as Router, Routes, Route, Navigate } from 'react-router-dom';

import LoginForm from './components/LoginForm';
import AdminDashboard from './components/Admin/AdminDashboard';
import CustomerList from './components/Admin/CustomerList';
import DoctorList from './components/Admin/DoctorList';
import AddUpdateCustomerForm from './components/Admin/AddUpdateCustomerForm';
import ClientDashboard from './components/Client/ClientDashboard';
import BookAppointmentForm from './components/Client/BookAppointmentForm';
import MyAppointments from './components/Client/MyAppointments';
import DoctorSearch from './components/Client/DoctorSearch';
import DoctorDashboard from './components/Doctor/DoctorDashboard';
import MyDoctorAppointments from './components/Doctor/MyDoctorAppointments';


export default function App() {

  const [loggedInUserType, setLoggedInUserType] = useState(null);
  const [loggedInUserId, setLoggedInUserId] = useState(null);

  const handleLoginSuccess = (userType, userData) => {

    setLoggedInUserType(userType);
    const idToStore = userData ? userData.id : null;
    setLoggedInUserId(idToStore);

    localStorage.setItem('loggedInUserType', userType);
    localStorage.setItem('loggedInUserId', idToStore);
  };

  useEffect(() => {

    const storedUserType = localStorage.getItem('loggedInUserType');
    const storedUserId = localStorage.getItem('loggedInUserId');

    if (storedUserType) {

      setLoggedInUserType(storedUserType);
      setLoggedInUserId(storedUserId === 'null' ? null : parseInt(storedUserId));
    }
  }, []);

  const getRedirectPath = () => {
    if (loggedInUserType === 'admin') {
      return '/admin';
    } else if (loggedInUserType === 'client') {
      return `/client/${loggedInUserId}`;
    } else if (loggedInUserType === 'doctor') {
      return `/doctor/${loggedInUserId}`;
    }
    return '/';
  };

  const handleLogout = () => {

    setLoggedInUserType(null);
    setLoggedInUserId(null);
    localStorage.clear();
    window.location.replace('/');
  };

  return (
    <Router>
      <div className="App">
        {loggedInUserType && (
          <button
            onClick={handleLogout}
            className="btn btn-danger position-absolute top-0 start-0 m-2 shadow"
            style={{ zIndex: 1000 }}
          >
            יציאה
          </button>
        )}

        <Routes>
          <Route
            path="/"
            element={loggedInUserType ? (
              <Navigate to={getRedirectPath()} replace />
            ) : (
              <LoginForm onLoginSuccess={handleLoginSuccess} />
            )}
          />

          {loggedInUserType === 'admin' && (
            <>
              <Route path="/admin" element={<AdminDashboard />} />
              <Route path="/admin/customers" element={<CustomerList />} />
              <Route path="/admin/customers/add" element={<AddUpdateCustomerForm />} />
              <Route path="/admin/customers/edit/:id" element={<AddUpdateCustomerForm />} />
              <Route path="/admin/doctors" element={<DoctorList />} />
            </>
          )}

          {loggedInUserType === 'client' && loggedInUserId && (
            <Route path="/client/:customerId/*" element={<ClientDashboard customerId={loggedInUserId} />}>
              <Route path="book-appointment" element={<BookAppointmentForm customerId={loggedInUserId} />} />
              <Route path="my-appointments" element={<MyAppointments customerId={loggedInUserId} />} />
              <Route path="search-doctors" element={<DoctorSearch />} />
              <Route index element={<MyAppointments customerId={loggedInUserId} />} />
            </Route>
          )}

          {loggedInUserType === 'doctor' && loggedInUserId && (
            <Route path="/doctor/:doctorId/*" element={<DoctorDashboard doctorId={loggedInUserId} />}>
              <Route path="my-appointments" element={<MyDoctorAppointments doctorId={loggedInUserId} />} />
              <Route index element={<MyDoctorAppointments doctorId={loggedInUserId} />} />
            </Route>
          )}

          <Route path="*" element={<div>404 - דף לא נמצא או גישה לא מורשית</div>} />
        </Routes>
      </div>
    </Router>
  );
}