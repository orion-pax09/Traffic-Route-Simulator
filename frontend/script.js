const API = "/api";

const state = {
    locations: [],
    roads: [],
    vehicles: [],
    selectedRoute: [],
    vehiclePositions: {},
    signals: []
};

const $ = id => document.getElementById(id);

const pageNames = {
    overview: "Overview",
    network: "Road Network",
    routes: "Route Planner",
    vehicles: "Vehicles",
    signals: "Traffic Signals",
    congestion: "Congestion",
    reports: "Reports"
};

// ======================================
// HELPERS
// ======================================

function escapeHTML(value) {
    return String(value).replace(/[&<>"']/g, c => ({
        "&": "&amp;",
        "<": "&lt;",
        ">": "&gt;",
        '"': "&quot;",
        "'": "&#39;"
    })[c]);
}

function toast(message) {
    const element = $("toast");
    element.textContent = message;
    element.classList.add("show");

    clearTimeout(window.toastTimer);

    window.toastTimer = setTimeout(() => {
        element.classList.remove("show");
    }, 2800);
}

async function api(path, body = null) {
    const options = body ? {
        method: "POST",
        headers: {
            "Content-Type": "application/x-www-form-urlencoded"
        },
        body: new URLSearchParams(body)
    } : {};

    const response = await fetch(`${API}/${path}`, options);
    const data = await response.json();

    if (!response.ok || data.success === false) {
        throw new Error(data.message || "Request failed.");
    }

    return data;
}

function locationName(id) {
    const location = state.locations.find(
        item => Number(item.id) === Number(id)
    );

    return location ? location.name : `ID ${id}`;
}

function locationOptions() {
    return state.locations.map(location => `
        <option value="${location.id}">
            ${escapeHTML(location.name)} (${location.id})
        </option>
    `).join("");
}

function nextAvailableId(items) {
    const used = new Set(items.map(item => Number(item.id)).filter(Number.isFinite));
    let id = 0;

    while (used.has(id)) id++;

    return id;
}

function refreshGeneratedIds() {
    const locationId = $("location-id");

    if (locationId && !locationId.dataset.userEditing) {
        locationId.value = nextAvailableId(state.locations);
    }

    const addVehicleForm = document.querySelector('[data-action="add_vehicle"]');
    const vehicleId = addVehicleForm?.querySelector('[name="id"]');

    if (vehicleId) {
        vehicleId.value = nextAvailableId(state.vehicles);
    }
}

function refreshVehicleOptions() {
    const options = state.vehicles.map(vehicle =>
        `<option value="${escapeHTML(vehicle.id)}">Vehicle ${escapeHTML(vehicle.id)} — ${escapeHTML(vehicle.type || "Vehicle")}</option>`
    ).join("");

    document.querySelectorAll(".vehicle-options").forEach(element => {
        const previous = element.value;

        element.innerHTML = `<option value="">Select vehicle</option>${options}`;

        if ([...element.options].some(option => option.value === previous)) {
            element.value = previous;
        }
    });
}

function estimateRouteMinutes(path) {
    let hours = 0;

    for (let i = 0; i < path.length - 1; i++) {
        const road = state.roads.find(item =>
            Number(item.from) === Number(path[i]) &&
            Number(item.to) === Number(path[i + 1])
        ) || state.roads.find(item =>
            item.bidirectional &&
            Number(item.from) === Number(path[i + 1]) &&
            Number(item.to) === Number(path[i])
        );

        if (!road) continue;

        const distance = Number(road.distance);
        const speed = Number(road.speed);

        if (distance > 0 && speed > 0) {
            hours += distance / speed;
        }
    }

    return hours * 60;
}

// ======================================
// CONNECTION STATUS
// ======================================

function connectionStatus(connected) {
    $("connection-label").textContent = connected
        ? "C++ backend connected"
        : "Backend offline";

    $("connection-pill").innerHTML = `
        <i></i>${connected ? "C++ Connected" : "Offline"}
    `;

    $("backend-notice").innerHTML = connected
        ? `<strong>Backend Connected</strong>
           <span>Dashboard is using the live C++ simulation state.</span>`
        : `<strong>Backend Offline</strong>
           <span>Start TrafficRouteWeb.exe to connect the dashboard.</span>`;
}

// ======================================
// NETWORK LOADING
// ======================================

async function loadNetwork() {
    try {
        const data = await api("network");

        state.locations = data.locations || [];
        state.roads = data.roads || [];

        renderNetwork();
        renderMap();

        connectionStatus(true);

    } catch (error) {
        connectionStatus(false);
        toast(error.message);
    }
}

function renderNetwork() {
    const openRoads = state.roads.filter(road => road.open).length;

    $("stat-locations").textContent = state.locations.length;
    $("stat-roads").textContent = state.roads.length;
    $("stat-open").textContent = openRoads;
    $("stat-closed").textContent = state.roads.length - openRoads;

    $("location-table").innerHTML =
        state.locations.map(location => `
            <tr>
                <td>${location.id}</td>
                <td>${escapeHTML(location.name)}</td>
            </tr>
        `).join("") ||
        `<tr><td colspan="2">No locations available.</td></tr>`;

    $("road-table").innerHTML =
        state.roads.map((road, index) => `
            <tr>
                <td>R${index + 1}</td>
                <td>${escapeHTML(locationName(road.from))}</td>
                <td>${escapeHTML(locationName(road.to))}</td>
                <td>${road.distance} km</td>
                <td>${road.speed} km/h</td>
                <td>${road.open ? "Open" : "Closed"}</td>
            </tr>
        `).join("") ||
        `<tr><td colspan="6">No roads available.</td></tr>`;

    const options = locationOptions();

    [
        "road-source",
        "road-destination",
        "route-start",
        "route-end"
    ].forEach(id => {
        const element = $(id);

        if (!element) return;

        const previous = element.value;

        element.innerHTML =
            `<option value="">Select location</option>` + options;

        if (previous) element.value = previous;
    });

    document.querySelectorAll(".location-options").forEach(element => {
        const previous = element.value;

        element.innerHTML =
            `<option value="">Select location</option>` + options;

        if (previous) element.value = previous;
    });

    refreshGeneratedIds();

    $("map-status").textContent =
        `${state.locations.length} locations and ${state.roads.length} directed roads loaded.`;
}

// ======================================
// CITY MAP RENDERER
// ======================================

function calculatePositions() {
    const width = 900;
    const height = 480;

    const positions = {};
    const count = state.locations.length;

    if (count === 0) return positions;

    const centerX = width / 2;
    const centerY = height / 2;

    const radiusX = Math.min(340, 100 + count * 24);
    const radiusY = Math.min(170, 60 + count * 12);

    state.locations.forEach((location, index) => {
        const angle = (2 * Math.PI * index / count) - Math.PI / 2;

        positions[location.id] = {
            x: centerX + Math.cos(angle) * radiusX,
            y: centerY + Math.sin(angle) * radiusY
        };
    });

    return positions;
}

function routeContains(from, to) {
    for (let i = 0; i < state.selectedRoute.length - 1; i++) {
        if (
            state.selectedRoute[i] == from &&
            state.selectedRoute[i + 1] == to
        ) {
            return true;
        }
    }

    return false;
}

function renderMapInto(container) {
    if (!container) return;

    const positions = calculatePositions();

    if (!state.locations.length) {
        container.innerHTML = `
            <div class="empty-state">
                Add locations and roads to display your network.
            </div>
        `;
        return;
    }

    const width = 900;
    const height = 480;

    let background = "";
    let roads = "";
    let nodes = "";
    let cars = "";

    // City grid
    for (let x = 0; x <= width; x += 50) {
        background += `
            <line x1="${x}" y1="0" x2="${x}" y2="${height}"
                class="city-grid"/>
        `;
    }

    for (let y = 0; y <= height; y += 50) {
        background += `
            <line x1="0" y1="${y}" x2="${width}" y2="${y}"
                class="city-grid"/>
        `;
    }

    // City blocks
    for (let y = 25; y < height; y += 100) {
        for (let x = 25; x < width; x += 120) {
            background += `
                <rect x="${x}" y="${y}" width="45" height="28"
                    rx="4" class="city-block"/>
            `;
        }
    }

    // Road connections and distance labels
    state.roads.forEach(road => {
        const a = positions[road.from];
        const b = positions[road.to];

        if (!a || !b) return;

        const selected = routeContains(road.from, road.to);

        const className = [
            "city-road",
            selected ? "route-active" : "",
            road.open ? "" : "road-closed"
        ].join(" ");

        const midX = (a.x + b.x) / 2;
        const midY = (a.y + b.y) / 2;

        roads += `
            <line x1="${a.x}" y1="${a.y}"
                x2="${b.x}" y2="${b.y}"
                class="city-road-outline"/>

            <line x1="${a.x}" y1="${a.y}"
                x2="${b.x}" y2="${b.y}"
                class="${className}"/>

            <g class="road-distance-label">
                <rect x="${midX - 23}" y="${midY - 10}"
                    width="46" height="20" rx="7"/>
                <text x="${midX}" y="${midY + 4}">
                    ${escapeHTML(road.distance)} km
                </text>
            </g>
        `;
    });

    // Junction nodes
    state.locations.forEach(location => {
        const p = positions[location.id];

        nodes += `
            <g>
                <circle cx="${p.x}" cy="${p.y}" r="23"
                    class="junction-halo"/>

                <circle cx="${p.x}" cy="${p.y}" r="11"
                    class="junction-node"/>

                <text x="${p.x}" y="${p.y + 38}"
                    class="junction-label">
                    ${escapeHTML(location.name)}
                </text>

                <text x="${p.x}" y="${p.y + 52}"
                    class="junction-id">
                    ID: ${location.id}
                </text>
            </g>
        `;
    });

    // Vehicle markers
    state.vehicles.forEach(vehicle => {
        const p = positions[vehicle.location];

        if (!p) return;

        const color = vehicle.arrived ? "#35b779" : "#f4bd55";

        cars += `
            <g>
                <circle cx="${p.x + 20}" cy="${p.y - 20}"
                    r="8" fill="${color}" class="vehicle-marker"/>

                <text x="${p.x + 20}" y="${p.y - 33}"
                    class="vehicle-label">
                    V${vehicle.id}
                </text>
            </g>
        `;
    });

    container.innerHTML = `
        <svg viewBox="0 0 ${width} ${height}"
            class="city-svg"
            role="img"
            aria-label="Traffic route network">

            ${background}
            ${roads}
            ${nodes}
            ${cars}

        </svg>
    `;
}

function renderMap() {
    renderMapInto($("city-map"));
    renderMapInto($("route-map"));
}

// ======================================
// VEHICLE REFRESH
// ======================================

async function loadVehicles() {
    try {
        const data = await api("vehicles");

        state.vehicles = data.vehicles || [];

        $("vehicle-status").textContent =
            `${state.vehicles.length} dashboard vehicles registered.`;

        $("vehicle-table").innerHTML =
            state.vehicles.map(vehicle => `
                <tr>
                    <td>${vehicle.id}</td>
                    <td>${escapeHTML(locationName(vehicle.location))}</td>
                    <td>${vehicle.destination < 0
                        ? "Not assigned"
                        : escapeHTML(locationName(vehicle.destination))}</td>
                    <td>${vehicle.arrived ? "Arrived" : "On route / waiting"}</td>
                </tr>
            `).join("") ||
            `<tr><td colspan="4">No web-registered vehicles.</td></tr>`;

        refreshVehicleOptions();
        refreshGeneratedIds();
        renderMap();

    } catch (error) {
        console.error(error);
    }
}

// ======================================
// NAVIGATION
// ======================================

function showView(name) {
    document.querySelectorAll(".view").forEach(view => {
        view.classList.toggle("active", view.id === `${name}-view`);
    });

    document.querySelectorAll(".nav-item").forEach(button => {
        button.classList.toggle("active", button.dataset.view === name);
    });

    $("page-title").textContent = pageNames[name] || "Overview";

    if (name === "vehicles") loadVehicles();
}

document.querySelectorAll("[data-view]").forEach(button => {
    button.addEventListener("click", () => showView(button.dataset.view));
});

document.querySelectorAll("[data-goto]").forEach(button => {
    button.addEventListener("click", () => showView(button.dataset.goto));
});

// ======================================
// ADD LOCATION
// ======================================

$("location-form").addEventListener("submit", async event => {
    event.preventDefault();

    try {
        const generatedId = nextAvailableId(state.locations);

        $("location-id").value = generatedId;

        await api("location", {
            id: generatedId,
            name: $("location-name").value.trim()
        });

        event.target.reset();

        await loadNetwork();

        toast("Location added successfully.");

    } catch (error) {
        toast(error.message);
    }
});

// ======================================
// ADD ROAD
// ======================================

$("road-form").addEventListener("submit", async event => {
    event.preventDefault();

    try {
        await api("road", {
            from: $("road-source").value,
            to: $("road-destination").value,
            distance: $("road-distance").value,
            speed: $("road-speed").value,
            bidirectional: $("road-bidirectional").checked
                ? "true" : "false"
        });

        event.target.reset();
        $("road-bidirectional").checked = true;

        await loadNetwork();

        toast("Road added successfully.");

    } catch (error) {
        toast(error.message);
    }
});

// ======================================
// FIND AND HIGHLIGHT ROUTE
// ======================================

$("route-form").addEventListener("submit", async event => {
    event.preventDefault();

    const from = $("route-start").value;
    const to = $("route-end").value;

    try {
        const data = await api("route", { from, to });

        state.selectedRoute = data.path || [];

        renderMap();

        const estimatedMinutes = estimateRouteMinutes(data.path || []);

        const timeText = estimatedMinutes > 0
            ? (estimatedMinutes >= 60
                ? `${Math.floor(estimatedMinutes / 60)} hr ${Math.round(estimatedMinutes % 60)} min`
                : `${Math.max(1, Math.round(estimatedMinutes))} min`)
            : "Unavailable (road speed data missing)";

        $("route-result").innerHTML = `
            <strong>Shortest route found</strong>

            <p>
                ${(data.path || []).map(id =>
                    escapeHTML(locationName(id))
                ).join(" → ")}
            </p>

            <div class="route-metrics">
                <span>
                    <small>Total distance</small>
                    <strong>${escapeHTML(data.distance)} km</strong>
                </span>

                <span>
                    <small>Estimated travel time</small>
                    <strong>${escapeHTML(timeText)}</strong>
                </span>
            </div>

            <small class="field-hint">
                Estimate uses each road's distance and speed limit;
                traffic delays are not included.
            </small>
        `;

        toast("Route highlighted on map.");

    } catch (error) {
        state.selectedRoute = [];

        renderMap();

        $("route-result").textContent = error.message;

        toast(error.message);
    }
});

// ======================================
// MODULE ACTION FORMS
// ======================================

document.addEventListener("submit", async event => {
    const form = event.target.closest(".action-form");

    if (!form) return;

    event.preventDefault();

    const button = form.querySelector("button");
    const output = form.querySelector(".action-output");

    button.disabled = true;

    try {
        const fields = Object.fromEntries(
            new FormData(form).entries()
        );

        if (form.dataset.action === "add_vehicle") {
            fields.id = nextAvailableId(state.vehicles);

            const idInput = form.querySelector('[name="id"]');

            if (idInput) {
                idInput.value = fields.id;
            }
        }

        const data = await api("action", {
            action: form.dataset.action,
            ...fields
        });

        output.textContent = data.output || data.message;

        toast(data.message);

        await loadNetwork();
        await loadVehicles();

    } catch (error) {
        output.textContent = error.message;
        toast(error.message);

    } finally {
        button.disabled = false;
    }
});

// ======================================
// REFRESH BUTTONS
// ======================================

$("refresh-map").addEventListener("click", async () => {
    await loadNetwork();
    await loadVehicles();

    toast("Map refreshed.");
});

$("refresh-vehicles").addEventListener("click", loadVehicles);

// ======================================
// INITIALIZE
// ======================================

async function initialize() {
    await loadNetwork();
    await loadVehicles();
}

initialize();

// Refresh state periodically.
// This reflects C++ changes made through the dashboard.
setInterval(() => {
    loadNetwork();
    loadVehicles();
}, 3000);