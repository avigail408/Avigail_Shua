import axios from 'axios';

const API_BASE_PATH = '/api/doctor';

export const getAllMeetsForDoctor = async (doctorId) => {
  const response = await axios.get(`${API_BASE_PATH}/${doctorId}/meets`);
  return response.data;
};

export const getMeetsForDoctorByDate = async (doctorId, date) => { 
  const response = await axios.get(`${API_BASE_PATH}/${doctorId}/meets/by-date?date=${date}`);
  return response.data;
};

export const cancelMeet = async (meetId, doctorId) => {
  await axios.delete(`${API_BASE_PATH}/meets/${meetId}/cancel?doctorId=${doctorId}`);
  return true; 
};