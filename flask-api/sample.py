"""
Sample Data Initialization Script
Run this after starting Flask to populate the system with example data
"""

import requests
import json

API = 'http://localhost:5000/api'

# Sample cities data - Uttarakhand Cities
cities = [
    {
        'name': 'Dehradun',
        'population': 803983,
        'damage_level': 7,
        'resources': 8000,
        'latitude': 30.3165,
        'longitude': 78.0322
    },
    {
        'name': 'Haridwar',
        'population': 310000,
        'damage_level': 8,
        'resources': 4000,
        'latitude': 29.9457,
        'longitude': 78.1642
    },
    {
        'name': 'Rishikesh',
        'population': 102000,
        'damage_level': 6,
        'resources': 5500,
        'latitude': 30.0869,
        'longitude': 78.2676
    },
    {
        'name': 'Nainital',
        'population': 41377,
        'damage_level': 4,
        'resources': 7000,
        'latitude': 29.3803,
        'longitude': 79.4636
    },
    {
        'name': 'Haldwani',
        'population': 156078,
        'damage_level': 5,
        'resources': 6500,
        'latitude': 29.2183,
        'longitude': 79.5130
    },
    {
        'name': 'Roorkee',
        'population': 118000,
        'damage_level': 3,
        'resources': 9000,
        'latitude': 29.8543,
        'longitude': 77.8880
    },
    {
        'name': 'Mussoorie',
        'population': 30118,
        'damage_level': 2,
        'resources': 4500,
        'latitude': 30.4598,
        'longitude': 78.0644
    },
    {
        'name': 'Rudrapur',
        'population': 154485,
        'damage_level': 4,
        'resources': 7500,
        'latitude': 28.9845,
        'longitude': 79.4007
    },
    {
        'name': 'Kashipur',
        'population': 121610,
        'damage_level': 3,
        'resources': 6000,
        'latitude': 29.2155,
        'longitude': 78.9579
    },
    {
        'name': 'Pithoragarh',
        'population': 56000,
        'damage_level': 9,
        'resources': 2000,
        'latitude': 29.5830,
        'longitude': 80.2189
    },
    {
        'name': 'Almora',
        'population': 35513,
        'damage_level': 5,
        'resources': 5000,
        'latitude': 29.5971,
        'longitude': 79.6591
    },
    {
        'name': 'Tehri',
        'population': 35000,
        'damage_level': 8,
        'resources': 3000,
        'latitude': 30.3904,
        'longitude': 78.4808
    }
]

# Sample roads data - Uttarakhand road network
roads = [
    # Main corridor routes
    {'src_name': 'Dehradun', 'dest_name': 'Mussoorie', 'distance': 35},
    {'src_name': 'Dehradun', 'dest_name': 'Rishikesh', 'distance': 45},
    {'src_name': 'Dehradun', 'dest_name': 'Haridwar', 'distance': 52},
    {'src_name': 'Dehradun', 'dest_name': 'Roorkee', 'distance': 68},
    {'src_name': 'Dehradun', 'dest_name': 'Tehri', 'distance': 92},
    
    # Haridwar connections
    {'src_name': 'Haridwar', 'dest_name': 'Rishikesh', 'distance': 25},
    {'src_name': 'Haridwar', 'dest_name': 'Roorkee', 'distance': 32},
    
    # Kumaon region connections
    {'src_name': 'Haldwani', 'dest_name': 'Nainital', 'distance': 40},
    {'src_name': 'Haldwani', 'dest_name': 'Rudrapur', 'distance': 40},
    {'src_name': 'Haldwani', 'dest_name': 'Kashipur', 'distance': 65},
    {'src_name': 'Haldwani', 'dest_name': 'Almora', 'distance': 82},
    
    # Nainital connections
    {'src_name': 'Nainital', 'dest_name': 'Almora', 'distance': 67},
    {'src_name': 'Almora', 'dest_name': 'Pithoragarh', 'distance': 156},
    
    # Eastern connections
    {'src_name': 'Rudrapur', 'dest_name': 'Kashipur', 'distance': 28},
    {'src_name': 'Kashipur', 'dest_name': 'Roorkee', 'distance': 90},
    
    # Inter-regional connections
    {'src_name': 'Roorkee', 'dest_name': 'Kashipur', 'distance': 90},
    {'src_name': 'Dehradun', 'dest_name': 'Nainital', 'distance': 285},
    {'src_name': 'Rishikesh', 'dest_name': 'Tehri', 'distance': 76},
]

# Sample disaster requests - Uttarakhand disaster scenarios
requests_data = [
    {'city_name': 'Haridwar', 'priority': 9, 'required_resources': 3500},
    {'city_name': 'Pithoragarh', 'priority': 10, 'required_resources': 2500},
    {'city_name': 'Tehri', 'priority': 8, 'required_resources': 2000},
    {'city_name': 'Rishikesh', 'priority': 7, 'required_resources': 1500},
    {'city_name': 'Dehradun', 'priority': 6, 'required_resources': 2800},
]

def add_cities():
    print("Adding cities...")
    city_ids = {}
    
    for city in cities:
        try:
            response = requests.post(f'{API}/city/add', json=city)
            result = response.json()
            if result['success']:
                city_ids[city['name']] = result['id']
                print(f"✓ Added {city['name']} (ID: {result['id']})")
            else:
                print(f"✗ Failed to add {city['name']}")
        except Exception as e:
            print(f"✗ Error adding {city['name']}: {e}")
    
    return city_ids

def add_roads(city_ids):
    print("\nAdding roads...")
    
    for road in roads:
        src_id = city_ids.get(road['src_name'])
        dest_id = city_ids.get(road['dest_name'])
        
        if src_id is not None and dest_id is not None:
            try:
                road_data = {
                    'src': src_id,
                    'dest': dest_id,
                    'distance': road['distance']
                }
                response = requests.post(f'{API}/road/add', json=road_data)
                result = response.json()
                if result['success']:
                    print(f"✓ Added road {road['src_name']} ↔ {road['dest_name']} ({road['distance']} km)")
                else:
                    print(f"✗ Failed to add road")
            except Exception as e:
                print(f"✗ Error adding road: {e}")
        else:
            print(f"✗ Could not find cities for road {road['src_name']} - {road['dest_name']}")

def add_requests(city_ids):
    print("\nAdding disaster requests...")
    
    for req in requests_data:
        city_id = city_ids.get(req['city_name'])
        
        if city_id is not None:
            try:
                request_data = {
                    'city_id': city_id,
                    'priority': req['priority'],
                    'required_resources': req['required_resources']
                }
                response = requests.post(f'{API}/request/add', json=request_data)
                result = response.json()
                if result['success']:
                    print(f"✓ Added request for {req['city_name']} (Priority: {req['priority']})")
                else:
                    print(f"✗ Failed to add request")
            except Exception as e:
                print(f"✗ Error adding request: {e}")
        else:
            print(f"✗ Could not find city {req['city_name']}")

def main():
    print("=" * 60)
    print("Disaster Relief System - Uttarakhand Data Initialization")
    print("=" * 60)
    print()
    print("Loading cities from Uttarakhand state...")
    print("  • 12 major cities")
    print("  • 18 road connections")
    print("  • 5 disaster scenarios")
    print()
    
    try:
        # Test connection
        response = requests.get(f'{API}/city/list')
        response.raise_for_status()
        print("✓ Connected to Flask API successfully\n")
    except Exception as e:
        print(f"✗ Could not connect to Flask API at {API}")
        print(f"  Error: {e}")
        print("  Make sure Flask is running on port 5000")
        return
    
    # Add data
    city_ids = add_cities()
    
    if city_ids:
        add_roads(city_ids)
        add_requests(city_ids)
    
    print("\n" + "=" * 60)
    print("Uttarakhand sample data initialization complete!")
    print("=" * 60)
    print()
    print("🏔️ Scenario: Uttarakhand faces multiple disaster situations")
    print("   - Haridwar: Flood damage (Priority 9)")
    print("   - Pithoragarh: Landslide critical (Priority 10)")
    print("   - Tehri: Dam area emergency (Priority 8)")
    print("   - Rishikesh: Tourist area affected (Priority 7)")
    print("   - Dehradun: Capital city support needed (Priority 6)")
    print()
    print("Next steps:")
    print("1. Open http://localhost:8000 in your browser")
    print("2. Visit the Map page to see Uttarakhand cities")
    print("3. Go to Allocate page to process disaster requests")
    print("4. Check Logs page to see all activities")
    print()
    print("🚨 Note: Roorkee has the most resources (9000)")
    print("   and can help nearby affected cities!")
    print()

if __name__ == '__main__':
    main()