import axios from 'axios';

const API_BASE = 'http://localhost:8080/api/records';

export const fetchPrefixMatches = (prefix) =>
  axios.get(`${API_BASE}/prefix`, { params: { q: prefix } });

export const fetchExactMatch = (query) =>
  axios.get(`${API_BASE}/exact`, { params: { q: query } });

export const fetchSortedRecords = () =>
  axios.get(`${API_BASE}/sorted`);

export const fetchRecentRecords = () =>
  axios.get(`${API_BASE}/recent`);

export const createRecord = (recordData) =>
  axios.post(API_BASE, recordData);

export const updateRecord = (id, recordData) =>
  axios.put(`${API_BASE}/${id}`, recordData);

export const deleteRecordById = (id, name) =>
  axios.delete(`${API_BASE}/${id}`, { params: { name } });