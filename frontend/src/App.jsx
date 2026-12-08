import { useState, useEffect } from 'react';
import {
  fetchPrefixMatches,
  fetchExactMatch,
  fetchSortedRecords,
  fetchRecentRecords,
  createRecord,
  updateRecord,
  deleteRecordById,
} from './services/api';

const EMPTY_FORM = {
  type: 'contact',
  name: '',
  phone: '',
  email: '',
  filePath: '',
  category: 'General',
};

export default function App() {
  const [records, setRecords] = useState([]);
  const [recent, setRecent] = useState([]);
  const [query, setQuery] = useState('');
  const [searchMode, setSearchMode] = useState('prefix');
  const [editingId, setEditingId] = useState(null);
  const [oldName, setOldName] = useState('');
  const [error, setError] = useState('');
  const [form, setForm] = useState(EMPTY_FORM);

  const loadData = async (prefix = '') => {
    try {
      const res = await fetchPrefixMatches(prefix);
      setRecords(res.data);
      const recRes = await fetchRecentRecords().catch(() => ({ data: [] }));
      setRecent(recRes.data);
      setError('');
    } catch {
      setError('Cannot connect to C++ Backend on port 8080.');
    }
  };

  useEffect(() => {
    loadData();
  }, []);

  const handleSearch = async (val) => {
    setQuery(val);
    setError('');
    if (!val.trim()) return loadData('');

    try {
      if (searchMode === 'prefix') {
        const res = await fetchPrefixMatches(val);
        setRecords(res.data);
      } else {
        const res = await fetchExactMatch(val);
        setRecords(res.data ? [res.data] : []);
      }
    } catch (err) {
      setRecords([]);
      setError(err.response?.data?.error || 'No matching record found.');
    }
  };

  const handleShowSorted = async () => {
    try {
      setQuery('');
      const res = await fetchSortedRecords();
      setRecords(res.data);
      setError('');
    } catch {
      setError('Failed to fetch sorted directory.');
    }
  };

  const handleSubmit = async (e) => {
    e.preventDefault();
    setError('');
    try {
      if (editingId) {
        await updateRecord(editingId, { ...form, oldName });
        setEditingId(null);
        setOldName('');
      } else {
        await createRecord(form);
      }
      setForm(EMPTY_FORM);
      loadData(query);
    } catch (err) {
      setError(err.response?.data?.error || 'Failed to save record.');
    }
  };

  const startEdit = (rec) => {
    setEditingId(rec.id);
    setOldName(rec.name);
    setForm({
      type: rec.type,
      name: rec.name,
      phone: rec.phone || '',
      email: rec.email || '',
      filePath: rec.filePath || '',
      category: rec.category || 'General',
    });
  };

  const cancelEdit = () => {
    setEditingId(null);
    setOldName('');
    setForm(EMPTY_FORM);
  };

  const handleDelete = async (rec) => {
    try {
      await deleteRecordById(rec.id, rec.name);
      if (editingId === rec.id) cancelEdit();
      loadData(query);
    } catch {
      setError('Failed to delete record.');
    }
  };

  return (
    <div style={{ maxWidth: '1050px', margin: '0 auto', padding: '24px', fontFamily: 'system-ui, sans-serif' }}>
      <h1>Smart Contact & Document Indexer (Group 10)</h1>
      {error && (
        <div style={{ background: '#fee2e2', color: '#991b1b', padding: '10px 14px', borderRadius: '6px', marginBottom: '16px' }}>
          {error}
        </div>
      )}

      {/* Add / Edit Record Form */}
      <form
        onSubmit={handleSubmit}
        style={{
          display: 'grid',
          gridTemplateColumns: 'repeat(3, 1fr)',
          gap: '10px',
          padding: '16px',
          background: '#f8fafc',
          border: '1px solid #e2e8f0',
          borderRadius: '8px',
          marginBottom: '24px',
        }}
      >
        <select value={form.type} onChange={(e) => setForm({ ...form, type: e.target.value })}>
          <option value="contact">Contact</option>
          <option value="document">Document Metadata</option>
        </select>
        <input required placeholder="Name / Document Title *" value={form.name} onChange={(e) => setForm({ ...form, name: e.target.value })} />
        <input placeholder="Category / Tag" value={form.category} onChange={(e) => setForm({ ...form, category: e.target.value })} />

        {form.type === 'contact' ? (
          <>
            <input placeholder="Phone Number" value={form.phone} onChange={(e) => setForm({ ...form, phone: e.target.value })} />
            <input placeholder="Email Address" value={form.email} onChange={(e) => setForm({ ...form, email: e.target.value })} />
          </>
        ) : (
          <input style={{ gridColumn: 'span 2' }} placeholder="File Path / Location" value={form.filePath} onChange={(e) => setForm({ ...form, filePath: e.target.value })} />
        )}

        <div style={{ display: 'flex', gap: '8px' }}>
          <button type="submit" style={{ flex: 1, background: editingId ? '#d97706' : '#2563eb', color: '#fff', border: 'none', padding: '8px', borderRadius: '4px', cursor: 'pointer' }}>
            {editingId ? 'Save Changes' : '+ Add Record'}
          </button>
          {editingId && (
            <button type="button" onClick={cancelEdit} style={{ padding: '8px', cursor: 'pointer' }}>
              Cancel
            </button>
          )}
        </div>
      </form>

      {/* Search & Sorted Controls */}
      <div style={{ display: 'flex', gap: '10px', marginBottom: '20px' }}>
        <select value={searchMode} onChange={(e) => setSearchMode(e.target.value)}>
          <option value="prefix">AVL Prefix Search (Name)</option>
          <option value="exact">Hash Exact Lookup (ID / Phone / Email)</option>
        </select>
        <input
          style={{ flex: 1, padding: '8px' }}
          placeholder={searchMode === 'prefix' ? 'Type name prefix (e.g., "Al")...' : 'Enter exact ID, phone, or email...'}
          value={query}
          onChange={(e) => handleSearch(e.target.value)}
        />
        <button type="button" onClick={handleShowSorted} style={{ padding: '8px 14px', cursor: 'pointer' }}>
          View All Sorted (A–Z)
        </button>
      </div>

      {/* Results Table */}
      <table border="1" cellPadding="10" style={{ width: '100%', borderCollapse: 'collapse', borderColor: '#cbd5e1', marginBottom: '24px' }}>
        <thead>
          <tr style={{ background: '#f1f5f9', textAlign: 'left' }}>
            <th>ID</th>
            <th>Type</th>
            <th>Name / Title</th>
            <th>Phone / Path</th>
            <th>Email</th>
            <th>Category</th>
            <th>Actions</th>
          </tr>
        </thead>
        <tbody>
          {records.length === 0 ? (
            <tr>
              <td colSpan="7" style={{ textAlign: 'center', color: '#64748b' }}>No records found.</td>
            </tr>
          ) : (
            records.map((r) => (
              <tr key={r.id}>
                <td>{r.id}</td>
                <td>{r.type}</td>
                <td>{r.name}</td>
                <td>{r.type === 'contact' ? r.phone : r.filePath}</td>
                <td>{r.email || '-'}</td>
                <td>{r.category}</td>
                <td style={{ display: 'flex', gap: '8px' }}>
                  <button onClick={() => startEdit(r)} style={{ cursor: 'pointer' }}>Edit</button>
                  <button onClick={() => handleDelete(r)} style={{ color: '#dc2626', cursor: 'pointer' }}>Delete</button>
                </td>
              </tr>
            ))
          )}
        </tbody>
      </table>

      {/* Linked List Recent History */}
      {recent.length > 0 && (
        <div style={{ background: '#f8fafc', padding: '14px', borderRadius: '8px', border: '1px solid #e2e8f0' }}>
          <h3 style={{ marginTop: 0 }}>Recently Accessed / Added (Linked List)</h3>
          <ul style={{ marginBottom: 0 }}>
            {recent.map((item) => (
              <li key={item.id}>{item.name} — <small>{item.id}</small></li>
            ))}
          </ul>
        </div>
      )}
    </div>
  );
}