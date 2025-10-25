import axios from 'axios';

const API_BASE_PATH = '/api'; 

export const loginClient = async (username, password) => {
  try {
    const response = await axios.post(`${API_BASE_PATH}/client/login`, {
      username,
      password,
    });
    return response.data; 
  } catch (error) {
    if (error.response) {
      throw new Error(error.response.data || 'שגיאה בהתחברות לקוח');
    }
    throw new Error('שגיאה כללית בהתחברות לקוח');
  }
};

export const loginAdmin = async (username, password) => {
  try {
    const response = await axios.post(`${API_BASE_PATH}/admin/login`, {
      username,
      password,
    });
    return response.data; 
  } catch (error) {
    if (error.response) {
      throw new Error(error.response.data || 'שגיאה בהתחברות מנהל');
    }
    throw new Error('שגיאה כללית בהתחברות מנהל');
  }
};

export const loginDoctor = async (username, password) => {
  try {
    const response = await axios.post(`${API_BASE_PATH}/doctor/login`, {
      username,
      password,
    });
    return response.data; 
  } catch (error) {
    if (error.response) {
      throw new Error(error.response.data || 'שגיאה בהתחברות רופא');
    }
    throw new Error('שגיאה כללית בהתחברות רופא');
  }
};