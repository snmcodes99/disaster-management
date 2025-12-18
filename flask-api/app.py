from flask import Flask, request, jsonify
from flask_cors import CORS
import sqlite3
import json
import ctypes
import os
import sys

app = Flask(__name__)
CORS(app)

# Load C backend library
BASE_DIR = os.path.dirname(os.path.abspath(__file__))

if sys.platform == 'win32':
    lib_path = os.path.join(BASE_DIR, "..", "backend", "backend.dll")
else:
    lib_path = os.path.join(BASE_DIR, "..", "backend", "backend.so")

backend = ctypes.CDLL(lib_path)

# Configure C function signatures
backend.backend_init.argtypes = []
backend.backend_init.restype = None

backend.backend_add_city.argtypes = [ctypes.c_char_p, ctypes.c_int, ctypes.c_int, 
                                      ctypes.c_int, ctypes.c_double, ctypes.c_double]
backend.backend_add_city.restype = ctypes.c_int

backend.backend_add_road.argtypes = [ctypes.c_int, ctypes.c_int, ctypes.c_int]
backend.backend_add_road.restype = None

backend.backend_shortest_path_json.argtypes = [ctypes.c_int, ctypes.c_int]
backend.backend_shortest_path_json.restype = ctypes.c_char_p

backend.backend_graph_json.argtypes = []
backend.backend_graph_json.restype = ctypes.c_char_p

backend.backend_allocate_resources.argtypes = []
backend.backend_allocate_resources.restype = ctypes.c_char_p

backend.backend_add_request.argtypes = [ctypes.c_int, ctypes.c_int, ctypes.c_int]
backend.backend_add_request.restype = ctypes.c_int

backend.backend_get_requests_json.argtypes = []
backend.backend_get_requests_json.restype = ctypes.c_char_p

# Initialize database
def init_db():
    conn = sqlite3.connect('disaster_relief.db')
    c = conn.cursor()
    
    c.execute('''CREATE TABLE IF NOT EXISTS cities
                 (id INTEGER PRIMARY KEY, name TEXT, population INTEGER,
                  damage_level INTEGER, resources INTEGER, 
                  latitude REAL, longitude REAL)''')
    
    c.execute('''CREATE TABLE IF NOT EXISTS roads
                 (id INTEGER PRIMARY KEY AUTOINCREMENT, 
                  src INTEGER, dest INTEGER, distance INTEGER)''')
    
    c.execute('''CREATE TABLE IF NOT EXISTS requests
                 (id INTEGER PRIMARY KEY, city_id INTEGER, 
                  priority INTEGER, required_resources INTEGER,
                  status TEXT, created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP)''')
    
    c.execute('''CREATE TABLE IF NOT EXISTS logs
                 (id INTEGER PRIMARY KEY AUTOINCREMENT,
                  action TEXT, details TEXT, 
                  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP)''')
    
    conn.commit()
    conn.close()

# Initialize backend
backend.backend_init()
init_db()

@app.route('/api/city/add', methods=['POST'])
def add_city():
    data = request.json
    name = data['name']
    pop = data['population']
    damage = data['damage_level']
    res = data['resources']
    lat = data['latitude']
    lon = data['longitude']
    
    city_id = backend.backend_add_city(
        name.encode('utf-8'), pop, damage, res, lat, lon
    )
    
    conn = sqlite3.connect('disaster_relief.db')
    c = conn.cursor()
    c.execute('INSERT INTO cities VALUES (?, ?, ?, ?, ?, ?, ?)',
              (city_id, name, pop, damage, res, lat, lon))
    c.execute('INSERT INTO logs (action, details) VALUES (?, ?)',
              ('add_city', f'Added city: {name}'))
    conn.commit()
    conn.close()
    
    return jsonify({'success': True, 'id': city_id})

@app.route('/api/city/list', methods=['GET'])
def list_cities():
    conn = sqlite3.connect('disaster_relief.db')
    c = conn.cursor()
    c.execute('SELECT * FROM cities')
    rows = c.fetchall()
    conn.close()
    
    cities = []
    for row in rows:
        cities.append({
            'id': row[0], 'name': row[1], 'population': row[2],
            'damage_level': row[3], 'resources': row[4],
            'latitude': row[5], 'longitude': row[6]
        })
    
    return jsonify({'cities': cities})

@app.route('/api/road/add', methods=['POST'])
def add_road():
    data = request.json
    src = data['src']
    dest = data['dest']
    dist = data['distance']
    
    backend.backend_add_road(src, dest, dist)
    
    conn = sqlite3.connect('disaster_relief.db')
    c = conn.cursor()
    c.execute('INSERT INTO roads (src, dest, distance) VALUES (?, ?, ?)',
              (src, dest, dist))
    c.execute('INSERT INTO logs (action, details) VALUES (?, ?)',
              ('add_road', f'Added road: {src} -> {dest} ({dist} km)'))
    conn.commit()
    conn.close()
    
    return jsonify({'success': True})

@app.route('/api/road/list', methods=['GET'])
def list_roads():
    conn = sqlite3.connect('disaster_relief.db')
    c = conn.cursor()
    c.execute('SELECT * FROM roads')
    rows = c.fetchall()
    conn.close()
    
    roads = []
    for row in rows:
        roads.append({
            'id': row[0], 'src': row[1], 'dest': row[2], 'distance': row[3]
        })
    
    return jsonify({'roads': roads})

@app.route('/api/request/add', methods=['POST'])
def add_request():
    data = request.json
    city_id = data['city_id']
    priority = data['priority']
    required = data['required_resources']
    
    req_id = backend.backend_add_request(city_id, priority, required)
    
    conn = sqlite3.connect('disaster_relief.db')
    c = conn.cursor()
    c.execute('INSERT INTO requests (id, city_id, priority, required_resources, status) VALUES (?, ?, ?, ?, ?)',
              (req_id, city_id, priority, required, 'pending'))
    c.execute('INSERT INTO logs (action, details) VALUES (?, ?)',
              ('add_request', f'Added disaster request for city {city_id}'))
    conn.commit()
    conn.close()
    
    return jsonify({'success': True, 'request_id': req_id})

@app.route('/api/request/list', methods=['GET'])
def list_requests():
    result_json = backend.backend_get_requests_json()
    result = json.loads(result_json.decode('utf-8'))
    return jsonify(result)

@app.route('/api/allocate', methods=['POST'])
def allocate():
    result_json = backend.backend_allocate_resources()
    result = json.loads(result_json.decode('utf-8'))
    
    conn = sqlite3.connect('disaster_relief.db')
    c = conn.cursor()
    
    for alloc in result['allocations']:
        if alloc['status'] == 'allocated':
            c.execute('UPDATE requests SET status = ? WHERE id = ?',
                      ('allocated', alloc['request_id']))
            c.execute('INSERT INTO logs (action, details) VALUES (?, ?)',
                      ('allocate', f"Allocated {alloc['allocated']} resources "
                       f"from {alloc['support_city']} to {alloc['affected_city']}"))
    
    conn.commit()
    conn.close()
    
    return jsonify(result)

@app.route('/api/logs', methods=['GET'])
def get_logs():
    conn = sqlite3.connect('disaster_relief.db')
    c = conn.cursor()
    c.execute('SELECT * FROM logs ORDER BY created_at DESC LIMIT 50')
    rows = c.fetchall()
    conn.close()
    
    logs = []
    for row in rows:
        logs.append({
            'id': row[0], 'action': row[1], 
            'details': row[2], 'created_at': row[3]
        })
    
    return jsonify({'logs': logs})

@app.route('/api/graph-info', methods=['GET'])
def graph_info():
    result_json = backend.backend_graph_json()
    result = json.loads(result_json.decode('utf-8'))
    return jsonify(result)

@app.route('/api/shortest-path', methods=['GET'])
def shortest_path():
    src = int(request.args.get('src'))
    dest = int(request.args.get('dest'))
    
    result_json = backend.backend_shortest_path_json(src, dest)
    result = json.loads(result_json.decode('utf-8'))
    
    if result['success']:
        conn = sqlite3.connect('disaster_relief.db')
        c = conn.cursor()
        c.execute('INSERT INTO logs (action, details) VALUES (?, ?)',
                  ('shortest_path', f"Computed path from {src} to {dest}: {result['distance']} km"))
        conn.commit()
        conn.close()
    
    return jsonify(result)

if __name__ == '__main__':
    app.run(debug=True, port=5000)