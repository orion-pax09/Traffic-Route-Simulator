const API="/api";
const state={locations:[],roads:[],vehicles:[],selectedRoute:[]};
const $=id=>document.getElementById(id);
const esc=v=>String(v??"").replace(/[&<>"']/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]));
let toastTimer,tipTimer;

function toast(message){const el=$("toast");el.textContent=message||"Operation completed.";el.classList.add("show");clearTimeout(toastTimer);toastTimer=setTimeout(()=>el.classList.remove("show"),2800)}
function tip(message){const el=$("tip");el.textContent=message;el.classList.add("show");clearTimeout(tipTimer);tipTimer=setTimeout(()=>el.classList.remove("show"),3500)}
async function api(path,body=null){
 const options=body?{method:"POST",headers:{"Content-Type":"application/x-www-form-urlencoded"},body:new URLSearchParams(body)}:{};
 const response=await fetch(`${API}/${path}`,options);
 let data;try{data=await response.json()}catch{throw new Error(`Server returned invalid response (${response.status}).`)}
 if(!response.ok||data.success===false)throw new Error(data.message||data.output||`Request failed (${response.status}).`);
 return data;
}
function locationOptions(){return state.locations.map(x=>`<option value="${esc(x.id)}">${esc(x.name)} (${esc(x.id)})</option>`).join("")}
function vehicleOptions(){return state.vehicles.map(v=>{const place=state.locations.find(l=>Number(l.id)===Number(v.location));return `<option value="${esc(v.id)}">Vehicle ${esc(v.id)} — ${esc(v.type||"Vehicle")} · at ${esc(place?.name??v.location)}</option>`}).join("")}
function refreshSelect(id,placeholder,options,keep=true){const el=$(id);if(!el)return;const old=keep?el.value:"";el.innerHTML=`<option value="">${placeholder}</option>${options}`;if(old&&[...el.options].some(o=>o.value===old))el.value=old}
function refreshControls(){
 const opts=locationOptions();
 ["road-source","road-destination","route-start","route-end","vehicle-location","vehicle-destination"].forEach(id=>refreshSelect(id,id==="road-source"?"From junction":id==="road-destination"?"To junction":id==="route-start"?"Start junction":id==="route-end"?"Destination":id==="vehicle-location"?"Current junction":"Destination",opts));
 refreshSelect("vehicle-select","Select vehicle",vehicleOptions());
 const used=state.vehicles.map(v=>Number(v.id)).filter(Number.isFinite);
 let id=1;while(used.includes(id))id++;
 if($("vehicle-id"))$("vehicle-id").value=id;
}
function positions(){
 const w=1200,h=760,n=state.locations.length,out={};if(!n)return out;
 const cx=w/2,cy=h/2,rx=Math.min(420,150+n*22),ry=Math.min(270,100+n*14);
 state.locations.forEach((loc,i)=>{const a=2*Math.PI*i/n-Math.PI/2;out[loc.id]={x:cx+Math.cos(a)*rx,y:cy+Math.sin(a)*ry}});
 return out;
}
function routeHas(a,b){
 for(let i=0;i<state.selectedRoute.length-1;i++){
  const x=Number(state.selectedRoute[i]),y=Number(state.selectedRoute[i+1]);
  if((x===Number(a)&&y===Number(b))||(x===Number(b)&&y===Number(a)))return true;
 }
 return false;
}
function renderMap(){
 const root=$("city-map");
 if(!state.locations.length){root.innerHTML='<div class="map-empty">Add junctions and roads to build your traffic graph.</div>';return}
 const p=positions(),w=1200,h=760;let bg="",roads="",labels="",nodes="",cars="";
 for(let x=0;x<=w;x+=50)bg+=`<line x1="${x}" y1="0" x2="${x}" y2="${h}" class="city-grid"/>`;
 for(let y=0;y<=h;y+=50)bg+=`<line x1="0" y1="${y}" x2="${w}" y2="${y}" class="city-grid"/>`;
 for(let y=25;y<h;y+=110)for(let x=25;x<w;x+=135)bg+=`<rect x="${x}" y="${y}" width="48" height="28" rx="4" class="city-block"/>`;
 state.roads.forEach(r=>{
  const a=p[r.from],b=p[r.to];if(!a||!b)return;
  const active=routeHas(r.from,r.to);
  const mx=(a.x+b.x)/2,my=(a.y+b.y)/2;
  const dx=b.x-a.x,dy=b.y-a.y,len=Math.hypot(dx,dy)||1;
  const ox=(-dy/len)*13,oy=(dx/len)*13;
  const distance=r.distance??r.distanceKm??r.weight??"—";
  const speed=r.speed??r.speedLimit??r.speedKmh??"—";
  roads+=`<line x1="${a.x}" y1="${a.y}" x2="${b.x}" y2="${b.y}" class="city-road-outline"/>
   <line x1="${a.x}" y1="${a.y}" x2="${b.x}" y2="${b.y}" class="city-road ${active?"route-active":""} ${r.open===false?"road-closed":""}"/>`;
  labels+=`<g class="road-info ${active?"road-info-active":""}">
   <rect x="${mx-39+ox}" y="${my-18+oy}" width="78" height="34" rx="6" class="road-info-bg"/>
   <text x="${mx+ox}" y="${my-4+oy}" class="road-distance">${esc(distance)} km</text>
   <text x="${mx+ox}" y="${my+9+oy}" class="road-speed">${esc(speed)} km/h</text>
  </g>`;
 });
 state.locations.forEach(l=>{const q=p[l.id];nodes+=`<g><circle cx="${q.x}" cy="${q.y}" r="23" class="junction-halo"/><circle cx="${q.x}" cy="${q.y}" r="11" class="junction-node"/><text x="${q.x}" y="${q.y+38}" class="junction-label">${esc(l.name)}</text><text x="${q.x}" y="${q.y+53}" class="junction-id">ID ${esc(l.id)}</text></g>`});
 state.vehicles.forEach(v=>{const q=p[v.location];if(!q)return;const color=v.arrived?"#20a36b":"#e5a12e";cars+=`<g><circle cx="${q.x+20}" cy="${q.y-20}" r="9" fill="${color}" class="vehicle-marker"/><text x="${q.x+20}" y="${q.y-34}" class="vehicle-label">V${esc(v.id)}</text></g>`});
 root.innerHTML=`<svg viewBox="0 0 ${w} ${h}" preserveAspectRatio="xMidYMid meet" role="img" aria-label="Live traffic network graph">${bg}${roads}${labels}${nodes}${cars}</svg>`;
}
async function loadNetwork(){
 const data=await api("network");state.locations=data.locations||[];state.roads=data.roads||[];
 $("stat-locations").textContent=state.locations.length;$("stat-roads").textContent=state.roads.length;
 $("stat-open").textContent=state.roads.filter(r=>r.open).length;$("stat-closed").textContent=state.roads.length-Number($("stat-open").textContent);
 $("map-status").textContent=`${state.locations.length} junctions, ${state.roads.length} roads`;
 refreshControls();renderMap();
}
async function loadVehicles(){
 const data=await api("vehicles");state.vehicles=data.vehicles||[];
 $("vehicle-status").textContent=`${state.vehicles.length} vehicles registered`;
 $("vehicle-table").innerHTML=state.vehicles.map(v=>`<tr><td>${esc(v.id)}</td><td>${esc(v.location)}</td><td>${esc(v.destination)}</td><td>${v.arrived?"Arrived":"Moving / waiting"}</td></tr>`).join("");
 refreshControls();renderMap();
}
function connected(ok,msg=""){const dot=$("status-dot");dot.classList.toggle("online",ok);$("connection-label").textContent=ok?"C++ backend connected":`Backend offline${msg?": "+msg:""}`}
async function refreshAll(){try{await loadNetwork();await loadVehicles();connected(true)}catch(e){connected(false,e.message)}}
function fieldsFor(action){
 const configs={
  remove_location:[["id","Junction ID","number"]],
  remove_road:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]],
  update_distance:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"],["distance","New distance (km)","number"]],
  update_speed:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"],["value","New speed (km/h)","number"]],
  close_road:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]],
  open_road:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]],
  dijkstra:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]],
  bfs:[["from","Start junction","select:locations"]],dfs:[["from","Start junction","select:locations"]],
  alternative:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"],["avoid_from","Avoid road from","select:locations"],["avoid_to","Avoid road to","select:locations"]],
  route_details:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]],
  route_distance:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]],
  route_time:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]],
  connectivity:[["from","Start junction","select:locations"]],
  remove_vehicle:[["id","Vehicle ID","select:vehicles"]],
  queue_vehicle:[["id","Vehicle ID","select:vehicles"],["from","Junction ID","select:locations"]],
  process_queue:[["from","Junction ID","select:locations"]],
  vehicle_info:[["id","Vehicle ID","select:vehicles"]],vehicle_status:[["id","Vehicle ID","select:vehicles"]],
  install_signal:[["id","Junction ID","select:locations"]],signal_red:[["id","Junction ID","select:locations"]],
  signal_yellow:[["id","Junction ID","select:locations"]],signal_green:[["id","Junction ID","select:locations"]],
  signal_timer:[["id","Junction ID","select:locations"]],
  emergency:[["id","Junction ID","select:locations"],["type","Emergency vehicle type","select:Ambulance|FireTruck|Police"]],
  set_capacity:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"],["capacity","Capacity","number"]],
  vehicle_entry:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]],
  vehicle_exit:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]],
  road_congestion:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]],
  congestion_route:[["from","Source junction","select:locations"],["to","Destination junction","select:locations"]]
 };
 return configs[action]||[];
}
function drawActionFields(){
 const action=$("action-select").value,host=$("action-fields");host.innerHTML="";
 fieldsFor(action).forEach(([name,label,type])=>{
  const wrap=document.createElement("label");wrap.className="full";wrap.textContent=label;
  let el;
  if(type==="select:locations"){el=document.createElement("select");el.innerHTML='<option value="">Select junction</option>'+locationOptions()}
  else if(type==="select:vehicles"){el=document.createElement("select");el.innerHTML='<option value="">Select vehicle</option>'+vehicleOptions()}
  else if(type.startsWith("select:")){el=document.createElement("select");el.innerHTML=type.slice(7).split("|").map(x=>`<option>${esc(x)}</option>`).join("")}
  else{el=document.createElement("input");el.type=type;el.placeholder=label;if(type==="number")el.step="1"}
  el.name=name;el.required=true;wrap.appendChild(el);host.appendChild(wrap);
 });
 const hints={
  queue_vehicle:"Choose a registered vehicle and the junction where it should wait in the queue.",
  process_queue:"Enter the junction ID to process its waiting queue.",
  install_signal:"The junction must already exist in the road network.",
  set_capacity:"Select an existing directed road and set its maximum vehicle capacity.",
  congestion_route:"Choose connected source and destination junctions to request a congestion-aware route.",
  emergency:"Emergency override gives priority to the selected emergency vehicle type at this junction."
 };
 tip(hints[action]||"Choose an operation, fill the required fields, then run it.");
}
async function runAction(action,extra={}){
 const formFields=Object.fromEntries([...$("action-fields").querySelectorAll("input,select")].map(el=>[el.name,el.value]));
 const fields={...formFields,...extra};
 try{
  const data=await api("action",{action,...fields});
  toast(data.message||data.output||"Operation completed.");
  tip(data.output||data.message||"Operation completed successfully.");
  await refreshAll();
  return data;
 }catch(e){toast(e.message);tip(`Could not complete action: ${e.message}`);throw e}
}
$("location-form").addEventListener("submit",async e=>{e.preventDefault();try{await api("location",{id:$("location-id").value,name:$("location-name").value.trim()});$("location-name").value="";await refreshAll();tip("Junction added. Now connect it to another junction using Add Road.");toast("Junction added successfully.")}catch(err){toast(err.message);tip(err.message)}});
$("road-form").addEventListener("submit",async e=>{e.preventDefault();try{await api("road",{from:$("road-source").value,to:$("road-destination").value,distance:$("road-distance").value,speed:$("road-speed").value,bidirectional:$("road-bidirectional").checked?"true":"false"});$("road-distance").value="";$("road-speed").value="";await refreshAll();tip("Road connected. You can now find a route between connected junctions.");toast("Road added successfully.")}catch(err){toast(err.message);tip(err.message)}});
$("route-form").addEventListener("submit",async e=>{e.preventDefault();try{const d=await api("route",{from:$("route-start").value,to:$("route-end").value});state.selectedRoute=d.path||[];renderMap();$("route-result").textContent=`${(d.path||[]).map(id=>state.locations.find(l=>Number(l.id)===Number(id))?.name||id).join(" → ")} | ${d.distance??""} km`;tip("Shortest route is highlighted in blue on the graph.");toast("Route highlighted.")}catch(err){state.selectedRoute=[];renderMap();$("route-result").textContent=err.message;toast(err.message);tip(err.message)}});
$("vehicle-register").addEventListener("submit",async e=>{e.preventDefault();try{const id=$("vehicle-id").value;await api("action",{action:"add_vehicle",id,type:$("vehicle-type").value,from:$("vehicle-location").value});await refreshAll();tip("Vehicle registered. Select it below to assign a destination and move it.");toast(`Vehicle ${id} registered.`)}catch(err){toast(err.message);tip(err.message)}});
$("assign-route").addEventListener("click",async()=>{const id=$("vehicle-select").value,to=$("vehicle-destination").value;if(!id||!to){tip("Select a vehicle and a destination first.");toast("Select vehicle and destination.");return}
 const selected=state.vehicles.find(v=>Number(v.id)===Number(id));
 if(selected && Number(selected.location)===Number(to)){const place=state.locations.find(l=>Number(l.id)===Number(to));const msg=`Vehicle ${id} is already at ${place?.name||"this junction"}. Choose a different destination.`;tip(msg);toast(msg);return}
 try{await api("action",{action:"assign_route",id,to});await refreshAll();tip("Route assigned. Use Move one junction to advance the vehicle.");}catch(e){toast(e.message);tip(e.message)}});
$("move-vehicle").addEventListener("click",async()=>{const id=$("vehicle-select").value;if(!id){tip("Select a registered vehicle first.");return}try{await api("action",{action:"move_vehicle",id});await refreshAll();tip("Move command sent. If the vehicle is on a road, use Complete road to finish traversal.");}catch(e){toast(e.message);tip(e.message)}});
$("complete-traversal").addEventListener("click",async()=>{const id=$("vehicle-select").value;if(!id){tip("Select a registered vehicle first.");return}try{await api("action",{action:"complete_traversal",id});await refreshAll();tip("Road traversal completion requested.");}catch(e){toast(e.message);tip(e.message)}});
$("action-select").addEventListener("change",drawActionFields);
$("run-action").addEventListener("click",()=>{const action=$("action-select").value;if(!action){tip("Choose an operation from the dropdown first.");return}const form=$("action-fields");if(!form.querySelectorAll("input,select").length&&fieldsFor(action).length){tip("Fill in the required fields first.");return}for(const el of form.querySelectorAll("input,select"))if(!el.reportValidity())return;runAction(action)});
$("advance-time").addEventListener("click",()=>{const value=$("advance-seconds").value;if(!value||Number(value)<1){tip("Enter the number of seconds to advance the simulation clock.");return}runAction("advance_time",{value})});
$("refresh-map").addEventListener("click",refreshAll);
document.addEventListener("focusin",e=>{const el=e.target;if(el.matches("input,select")){const t=el.placeholder||el.closest("label")?.textContent||"Choose a value";tip(`Enter or select: ${t}.`)}});
document.addEventListener("pointerover",e=>{const b=e.target.closest("button");if(b&&b.title)tip(b.title)});
refreshAll();
setInterval(()=>{if(!document.hidden)refreshAll()},4000);
