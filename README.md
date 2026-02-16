# Point-In-Polygon Ray Casting Algorithm

A C++ application that performs point-in-polygon spatial queries by loading points and polygons from MySQL, then determining which points lie inside which polygons using the ray casting algorithm.

## Features

- Connects to MySQL/MariaDB and fetches query points and polygon definitions
- Implements ray casting (even-odd rule) for point-in-polygon containment tests
- Parses polygon coordinates from JSON-like arrays (`[[x,y],[x,y],...]`)
- Docker-based development environment with MariaDB

## Prerequisites

- Docker and Docker Compose (for containerized setup)
- Or locally: C++17 compiler, CMake 3.10+, MySQL Connector/C++

## Project Structure

```
.
├── cpp-code/
│   ├── source/
│   │   └── main.cpp       # Main application
│   ├── CMakeLists.txt
│   └── Dockerfile         # C++ build environment
├── mysql/
│   └── init.sql           # Database initialization
├── .devcontainer/
│   └── devcontainer.json  # VS Code dev container config
└── docker-compose.yaml
```

## Quick Start

### Using Docker

1. **Start the environment:**
   ```bash
   # Optional: copy .env.example to .env and customize credentials
   docker-compose up -d db
   ```

2. **Build and run the C++ app** (inside the C++ container or after building locally):
   ```bash
   docker-compose run cpp bash
   mkdir -p build && cd build
   cmake ..
   make
   ./main
   ```

### Using VS Code Dev Container

Open the project in VS Code and use **Dev Containers** to get a pre-configured C++ environment with MariaDB support.

## Database Schema

The application expects the following tables:

### `query_points`

| Column | Type    |
|--------|---------|
| id     | INT     |
| x      | DOUBLE  |
| y      | DOUBLE  |

### `polygons`

| Column | Type        |
|--------|-------------|
| id     | INT         |
| points | TEXT/VARCHAR |

The `points` column should contain JSON-style coordinate arrays: `[[x1,y1],[x2,y2],...]`

### Example schema

```sql
CREATE TABLE query_points (
    id INT PRIMARY KEY,
    x DOUBLE NOT NULL,
    y DOUBLE NOT NULL
);

CREATE TABLE polygons (
    id INT PRIMARY KEY,
    points TEXT NOT NULL
);

-- Example data
INSERT INTO query_points (id, x, y) VALUES (1, 0.5, 0.5);
INSERT INTO polygons (id, points) VALUES (1, '[[0,0],[1,0],[1,1],[0,1]]');
```

## Configuration

**Docker (MariaDB):** Credentials can be set via environment variables. Copy `.env.example` to `.env` and customize; `.env` is gitignored.

**Application:** The C++ app reads database connection settings from `config/config.h` (gitignored). The config must provide:

- `server` – database host
- `port` – database port
- `username` – database user
- `password` – database password
- `schema` – database name

With Docker Compose, the default MariaDB setup uses `user` / `pass` for `testdb` on port `3307` (host) / `3306` (container).

## Building Locally

```bash
cd cpp-code
mkdir build && cd build
cmake ..
make
./main
```

Ensure MySQL Connector/C++ is installed (e.g. `libmysqlcppconn-dev` on Ubuntu/Debian).

## Algorithm

Point-in-polygon detection uses the **ray casting algorithm**:

1. Cast a horizontal ray from the point to the right
2. Count how many polygon edges the ray crosses
3. Odd number of crossings → point is inside; even → outside

Time complexity is O(n) per point, where n is the number of polygon vertices.
