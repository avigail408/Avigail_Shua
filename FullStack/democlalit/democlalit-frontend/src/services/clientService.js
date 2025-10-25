import axios from 'axios';

const API_BASE_PATH_CLIENT = 'http://localhost:8080/api/client';

/**
 * @param {object} searchParams
 * @param {string} [searchParams.name]
 * @param {string} [searchParams.doctorType]
 * @param {number} [searchParams.minSeniority]
 * @param {number} [searchParams.minRating]
 * @param {string} [searchParams.availableDateTime]
 * @returns {Promise<Array>}
 */
export const searchDoctors = async (searchParams) => {
    const params = {};
    if (searchParams.name) params.name = searchParams.name;
    if (searchParams.doctorType) params.doctorType = searchParams.doctorType;
    if (searchParams.minSeniority !== undefined && searchParams.minSeniority !== null && searchParams.minSeniority !== '') {
        params.minSeniority = searchParams.minSeniority;
    }
    if (searchParams.minRating !== undefined && searchParams.minRating !== null && searchParams.minRating !== '') {
        params.minRating = searchParams.minRating;
    }
    if (searchParams.availableDateTime) {
        params.availableDateTime = searchParams.availableDateTime;
    }

    try {
        const response = await axios.get(`${API_BASE_PATH_CLIENT}/doctors/search`, { params });
        return Array.isArray(response.data) ? response.data : [];
    } catch (error) {
        console.error("שגיאה בחיפוש רופאים:", error.response?.data || error.message);
        return [];
    }
};

export const loginAndGetCustomer = async (credentials) => {
    const response = await axios.post(`${API_BASE_PATH_CLIENT}/login`, credentials);
    return response.data;
};

export const getAllMeetsForCustomer = async (customerId) => {
    const response = await axios.get(`${API_BASE_PATH_CLIENT}/${customerId}/meets`);
    return response.data;
};

export const getMeetsForCustomerByDate = async (customerId, date) => {
    const response = await axios.get(`${API_BASE_PATH_CLIENT}/${customerId}/meets/by-date?date=${date}`);
    return response.data;
};

export const bookAppointment = async (customerId, doctorId, dateTime) => {
    const response = await axios.post(`${API_BASE_PATH_CLIENT}/${customerId}/book-appointment?doctorId=${doctorId}&dateTime=${dateTime}`);
    return response.data;
};

export const cancelAppointment = async (meetId, customerId) => {
    const response = await axios.delete(`${API_BASE_PATH_CLIENT}/meets/${meetId}/cancel?customerId=${customerId}`);
    return response.data;
};