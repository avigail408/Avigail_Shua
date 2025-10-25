import axios from 'axios';

const API_BASE_PATH = '/api/admin';

export const addCustomer = async (customerData) => {
  const response = await axios.post(`${API_BASE_PATH}/customers`, customerData);
  return response.data;
};

export const updateCustomer = async (id, customerData) => {
  const response = await axios.put(`${API_BASE_PATH}/customers/${id}`, customerData);
  return response.data;
};

export const removeCustomer = async (id) => {
  await axios.delete(`${API_BASE_PATH}/customers/${id}`);
  return true; 
};

export const getAllCustomers = async () => {
  const response = await axios.get(`${API_BASE_PATH}/customers`);
  return response.data;
};

export const getCustomerById = async (id) => {
  const response = await axios.get(`${API_BASE_PATH}/customers/${id}`);
  return response.data;
};

export const getAllDoctors = async () => {
  const response = await axios.get(`${API_BASE_PATH}/doctors`);
  return response.data;
};

export const removeDoctor = async (id) => {
  await axios.delete(`${API_BASE_PATH}/doctors/${id}`);
  return true; 
};