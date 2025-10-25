import React, { useState } from 'react';
import {
    searchDoctors,
} from '../../services/clientService';

export default function DoctorSearch() {
    const [searchParams, setSearchParams] = useState({
        name: '',
        doctorType: '',
        minSeniority: '',
        minRating: '',
        availableDateTime: ''
    });

    const [doctors, setDoctors] = useState([]);
    const [message, setMessage] = useState('');
    const [loading, setLoading] = useState(false);

    const handleChange = (e) => {
        const { name, value } = e.target;
        setSearchParams(prevParams => ({
            ...prevParams,
            [name]: value
        }));
    };

    const handleSearch = async (e) => {
        e.preventDefault();
        setMessage('');
        setDoctors([]);
        setLoading(true);

        try {
            const paramsToSend = {
                ...searchParams,
                minSeniority: searchParams.minSeniority ? parseInt(searchParams.minSeniority) : undefined,
                minRating: searchParams.minRating ? parseInt(searchParams.minRating) : undefined,
            };

            const results = await searchDoctors(paramsToSend);

            setDoctors(results);
            if (results.length === 0) {
                setMessage("אין רופא מתאים לקריטריונים שהוזנו.");
            } else {
                setMessage('');
            }
        } catch (error) {
            setMessage(`שגיאה בחיפוש רופאים: ${error.response && error.response.data && error.response.data.message ? error.response.data.message : error.message}`);
            console.error("שגיאה בחיפוש רופאים:", error);
        } finally {
            setLoading(false);
        }
    };

    return (
        <div className="search-doctors-container rtl-right" style={{ padding: '20px', direction: 'rtl', textAlign: 'right' }}>
            <h3 style={{ textAlign: 'right' }}>חיפוש רופאים</h3>
            {message && (
                <p className={`mt-4 p-2 rounded ${message.includes('אין רופא מתאים') || message.includes('שגיאה') ? 'bg-danger-subtle text-danger border border-danger' : 'bg-info-subtle text-info border border-info'}`} style={{ textAlign: 'right' }}>
                    {message}
                </p>
            )}

            <form onSubmit={handleSearch} className="search-form" style={{ direction: 'rtl', textAlign: 'right' }}>
                <div className="mb-3">
                    <label htmlFor="name" className="form-label w-100">שם רופא:</label>
                    <input
                        type="text"
                        id="name"
                        name="name"
                        value={searchParams.name}
                        onChange={handleChange}
                        className="form-control"
                        style={{ textAlign: 'right' }}
                    />
                </div>
                <div className="mb-3">
                    <label htmlFor="doctorType" className="form-label w-100">סוג רופא:</label>
                    <select
                        id="doctorType"
                        name="doctorType"
                        value={searchParams.doctorType}
                        onChange={handleChange}
                        className="form-select"
                        style={{ textAlign: 'right' }}
                    >
                        <option value="">בחר סוג</option>
                        <option value="FAMILY">משפחה</option>
                        <option value="SPECIALIST">מומחה</option>
                        <option value="OTHER">אחר</option>
                    </select>
                </div>
                <div className="mb-3">
                    <label htmlFor="minSeniority" className="form-label w-100">ותק מינימלי (שנים):</label>
                    <input
                        type="number"
                        id="minSeniority"
                        name="minSeniority"
                        value={searchParams.minSeniority}
                        onChange={handleChange}
                        min="0"
                        className="form-control"
                        style={{ textAlign: 'right' }}
                    />
                </div>
                <div className="mb-3">
                    <label htmlFor="minRating" className="form-label w-100">דירוג מינימלי (1-10):</label>
                    <input
                        type="number"
                        id="minRating"
                        name="minRating"
                        value={searchParams.minRating}
                        onChange={handleChange}
                        min="1" max="10"
                        className="form-control"
                        style={{ textAlign: 'right' }}
                    />
                </div>
                <div className="mb-3">
                    <label htmlFor="availableDateTime" className="form-label w-100">זמין בתאריך ושעה:</label>
                    <input
                        type="datetime-local"
                        id="availableDateTime"
                        name="availableDateTime"
                        value={searchParams.availableDateTime}
                        onChange={handleChange}
                        className="form-control"
                        style={{ textAlign: 'right' }}
                    />
                </div>
                <button type="submit" className="btn btn-primary fw-bold w-100" disabled={loading}>
                    {loading ? 'מחפש...' : 'חפש רופא'}
                </button>
            </form>

            <hr className="my-4" />

            <div className="search-results" style={{ direction: 'rtl', textAlign: 'right' }}>
                {loading && <p>טוען רופאים...</p>}
                {!loading && doctors.length > 0 && (
                    <table className="table table-bordered table-hover text-end">
                        <thead className="table-light">
                            <tr>
                                <th>שם</th>
                                <th>סוג</th>
                                <th>ותק</th>
                                <th>דירוג</th>
                            </tr>
                        </thead>
                        <tbody>
                            {doctors.map(doctor => (
                                <tr key={doctor.id}>
                                    <td>{doctor.name}</td>
                                    <td>{doctor.doctorType}</td>
                                    <td>{doctor.seniority}</td>
                                    <td>{doctor.ratings}</td>
                                </tr>
                            ))}
                        </tbody>
                    </table>
                )}
                {!loading && doctors.length === 0 && !message.includes('שגיאה') && (
                    <p>אין רופא מתאים.</p>
                )}
            </div>
        </div>
    );
}