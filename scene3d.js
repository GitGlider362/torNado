(() => {
  "use strict";

  const canvas = document.getElementById("scene");
  const gl = canvas.getContext("webgl", { alpha: true, antialias: true });
  if (!gl) {
    throw new Error("This browser does not support the WebGL required by the 3D scene.");
  }

  const vertexShader = `
    attribute vec3 aPosition;
    attribute vec3 aNormal;
    attribute vec3 aColor;
    uniform mat4 uViewProjection;
    uniform mat4 uModel;
    uniform vec3 uCamera;
    varying vec3 vNormal;
    varying vec3 vColor;
    varying float vDistance;
    void main() {
      vec4 worldPosition = uModel * vec4(aPosition, 1.0);
      gl_Position = uViewProjection * worldPosition;
      vNormal = normalize(mat3(uModel) * aNormal);
      vColor = aColor;
      vDistance = distance(worldPosition.xyz, uCamera);
    }
  `;
  const fragmentShader = `
    precision mediump float;
    uniform vec3 uSunDirection;
    uniform vec3 uFogColor;
    varying vec3 vNormal;
    varying vec3 vColor;
    varying float vDistance;
    void main() {
      float diffuse = max(dot(normalize(vNormal), normalize(uSunDirection)), 0.0);
      float light = 0.42 + diffuse * 0.68;
      vec3 shaded = pow(max(vColor * light, 0.0), vec3(0.88));
      float fog = smoothstep(75.0, 235.0, vDistance);
      gl_FragColor = vec4(mix(shaded, uFogColor, fog), 1.0);
    }
  `;

  function compileShader(type, source) {
    const shader = gl.createShader(type);
    gl.shaderSource(shader, source);
    gl.compileShader(shader);
    if (!gl.getShaderParameter(shader, gl.COMPILE_STATUS)) {
      const message = gl.getShaderInfoLog(shader) || "Unknown shader error";
      gl.deleteShader(shader);
      throw new Error(message);
    }
    return shader;
  }

  const program = gl.createProgram();
  gl.attachShader(program, compileShader(gl.VERTEX_SHADER, vertexShader));
  gl.attachShader(program, compileShader(gl.FRAGMENT_SHADER, fragmentShader));
  gl.linkProgram(program);
  if (!gl.getProgramParameter(program, gl.LINK_STATUS)) {
    throw new Error(gl.getProgramInfoLog(program) || "Unable to link the 3D scene shaders.");
  }
  gl.useProgram(program);

  const attributes = {
    position: gl.getAttribLocation(program, "aPosition"),
    normal: gl.getAttribLocation(program, "aNormal"),
    color: gl.getAttribLocation(program, "aColor")
  };
  const uniforms = {
    viewProjection: gl.getUniformLocation(program, "uViewProjection"),
    model: gl.getUniformLocation(program, "uModel"),
    camera: gl.getUniformLocation(program, "uCamera"),
    sunDirection: gl.getUniformLocation(program, "uSunDirection"),
    fogColor: gl.getUniformLocation(program, "uFogColor")
  };

  const palette = {
    sand: [0.69, 0.49, 0.33],
    paleSand: [0.78, 0.60, 0.42],
    clay: [0.57, 0.34, 0.25],
    adobe: [0.47, 0.27, 0.22],
    adobeLight: [0.71, 0.43, 0.31],
    roof: [0.30, 0.28, 0.24],
    wood: [0.34, 0.25, 0.19],
    darkWood: [0.19, 0.18, 0.15],
    teal: [0.24, 0.43, 0.43],
    window: [0.38, 0.55, 0.54],
    litWindow: [0.84, 0.62, 0.36],
    cactus: [0.27, 0.37, 0.28],
    cactusLight: [0.39, 0.48, 0.34],
    rock: [0.48, 0.38, 0.30],
    storm: [0.18, 0.22, 0.23],
    stormLight: [0.27, 0.31, 0.31]
  };

  function createMesh() {
    return { values: [] };
  }

  function vertex(mesh, point, normal, color) {
    mesh.values.push(
      point[0], point[1], point[2],
      normal[0], normal[1], normal[2],
      color[0], color[1], color[2]
    );
  }

  function normalFor(a, b, c) {
    const ux = b[0] - a[0], uy = b[1] - a[1], uz = b[2] - a[2];
    const vx = c[0] - a[0], vy = c[1] - a[1], vz = c[2] - a[2];
    const nx = uy * vz - uz * vy, ny = uz * vx - ux * vz, nz = ux * vy - uy * vx;
    const length = Math.hypot(nx, ny, nz) || 1;
    return [nx / length, ny / length, nz / length];
  }

  function triangle(mesh, a, b, c, color) {
    const normal = normalFor(a, b, c);
    vertex(mesh, a, normal, color);
    vertex(mesh, b, normal, color);
    vertex(mesh, c, normal, color);
  }

  function quad(mesh, a, b, c, d, color) {
    triangle(mesh, a, b, c, color);
    triangle(mesh, a, c, d, color);
  }

  function box(mesh, x, y, z, width, height, depth, color) {
    const x0 = x - width / 2, x1 = x + width / 2;
    const y0 = y - height / 2, y1 = y + height / 2;
    const z0 = z - depth / 2, z1 = z + depth / 2;
    quad(mesh, [x0,y0,z1], [x1,y0,z1], [x1,y1,z1], [x0,y1,z1], color);
    quad(mesh, [x1,y0,z0], [x0,y0,z0], [x0,y1,z0], [x1,y1,z0], color);
    quad(mesh, [x0,y0,z0], [x0,y0,z1], [x0,y1,z1], [x0,y1,z0], color);
    quad(mesh, [x1,y0,z1], [x1,y0,z0], [x1,y1,z0], [x1,y1,z1], color);
    quad(mesh, [x0,y1,z1], [x1,y1,z1], [x1,y1,z0], [x0,y1,z0], color);
    quad(mesh, [x0,y0,z0], [x1,y0,z0], [x1,y0,z1], [x0,y0,z1], color);
  }

  function prism(mesh, points, bottom, top, color) {
    const upper = points.map((point) => [point[0], top, point[1]]);
    const lower = points.map((point) => [point[0], bottom, point[1]]);
    for (let i = 0; i < points.length; i++) {
      const next = (i + 1) % points.length;
      const shade = color.map((channel) => Math.max(0, channel * (i % 2 ? 0.89 : 1.03)));
      quad(mesh, lower[i], lower[next], upper[next], upper[i], shade);
    }
    for (let i = 1; i < upper.length - 1; i++) {
      triangle(mesh, upper[0], upper[i + 1], upper[i], color);
    }
  }

  function cylinder(mesh, x, z, baseY, radius, height, color, sides = 8, topRadius = radius) {
    for (let i = 0; i < sides; i++) {
      const a = (i / sides) * Math.PI * 2;
      const b = ((i + 1) / sides) * Math.PI * 2;
      const lowerA = [x + Math.cos(a) * radius, baseY, z + Math.sin(a) * radius];
      const lowerB = [x + Math.cos(b) * radius, baseY, z + Math.sin(b) * radius];
      const upperB = [x + Math.cos(b) * topRadius, baseY + height, z + Math.sin(b) * topRadius];
      const upperA = [x + Math.cos(a) * topRadius, baseY + height, z + Math.sin(a) * topRadius];
      const side = color.map((channel) => channel * (0.84 + (i % 3) * 0.08));
      quad(mesh, lowerA, lowerB, upperB, upperA, side);
      triangle(mesh, [x,baseY+height,z], upperA, upperB, color);
    }
  }

  function sphere(mesh, x, y, z, rx, ry, rz, color, bands = 6, segments = 9) {
    for (let band = 0; band < bands; band++) {
      const phi0 = Math.PI * band / bands;
      const phi1 = Math.PI * (band + 1) / bands;
      for (let segment = 0; segment < segments; segment++) {
        const theta0 = 2 * Math.PI * segment / segments;
        const theta1 = 2 * Math.PI * (segment + 1) / segments;
        const point = (phi, theta) => [
          x + rx * Math.sin(phi) * Math.cos(theta),
          y + ry * Math.cos(phi),
          z + rz * Math.sin(phi) * Math.sin(theta)
        ];
        const a = point(phi0, theta0), b = point(phi1, theta0);
        const c = point(phi1, theta1), d = point(phi0, theta1);
        const shade = color.map((channel) => channel * (0.87 + ((segment + band) % 3) * 0.065));
        quad(mesh, a, b, c, d, shade);
      }
    }
  }

  function bufferMesh(mesh, usage) {
    const buffer = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, buffer);
    gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(mesh.values), usage || gl.STATIC_DRAW);
    return { buffer, count: mesh.values.length / 9 };
  }

  const worldMesh = createMesh();
  const stormMesh = createMesh();

  function buildTerrain() {
    box(worldMesh, 0, -0.35, 0, 300, 0.7, 300, palette.sand);
    const mesas = [
      [-68, 53, 24, 16, 26], [69, 74, 25, 18, 31], [-103, 115, 32, 24, 38],
      [105, 114, 30, 22, 32], [-88, -48, 22, 16, 24], [93, -70, 26, 19, 28],
      [-33, 121, 18, 14, 22], [37, -113, 31, 19, 34], [125, 11, 18, 24, 27],
      [-128, 1, 21, 19, 34], [-17, 145, 39, 20, 37], [-42, 22, 17, 13, 15],
      [48, 31, 19, 15, 18], [84, -13, 15, 19, 17]
    ];
    mesas.forEach(([x,z,rx,rz,height], index) => {
      const points = [];
      const sides = 7 + index % 3;
      for (let i = 0; i < sides; i++) {
        const angle = (i / sides) * Math.PI * 2;
        const wobble = 0.78 + ((i * 7 + index * 3) % 5) * 0.065;
        points.push([x + Math.cos(angle) * rx * wobble, z + Math.sin(angle) * rz * wobble]);
      }
      prism(worldMesh, points, -0.05, height, index % 2 ? palette.clay : palette.rock);
    });
    sphere(worldMesh, -31, 39, 112, 6.5, 6.5, 6.5, [0.91,0.70,0.44], 8, 14);
    sphere(worldMesh, -44, 33, 85, 10, 2.0, 5.0, [0.78,0.73,0.66], 5, 10);
    sphere(worldMesh, 26, 36, 128, 13, 2.5, 6.5, [0.76,0.71,0.65], 5, 10);

    // A pale dirt track points directly to the station's open front door.
    box(worldMesh, 0, 0.012, -31, 3.2, 0.025, 40, [0.78,0.61,0.43]);
    for (let side = -1; side <= 1; side += 2) {
      for (let post = 0; post < 8; post++) {
        const z = -18 + post * 5;
        box(worldMesh, side * 9.2, 0.75, z, 0.12, 1.5, 0.12, palette.wood);
      }
      box(worldMesh, side * 9.2, 1.05, 0, 0.09, 0.09, 36, palette.wood);
    }
  }

  function buildStation() {
    // Ground floor, lit entry, and the thick reinforced adobe walls.
    box(worldMesh, 0, 0.06, 0, 13, 0.18, 12, palette.darkWood);
    box(worldMesh, 0, 0.20, 0, 11.9, 0.16, 10.8, palette.adobeLight);
    box(worldMesh, -3.48, 2.05, -5.78, 5.0, 3.7, 0.44, palette.adobe);
    box(worldMesh, 3.48, 2.05, -5.78, 5.0, 3.7, 0.44, palette.adobe);
    box(worldMesh, 0, 3.55, -5.78, 1.95, 0.75, 0.44, palette.adobe);
    box(worldMesh, 0, 2.0, 5.78, 12.8, 3.8, 0.44, palette.adobe);
    box(worldMesh, -6.18, 2.0, 0, 0.44, 3.8, 11.2, palette.adobe);
    box(worldMesh, 6.18, 2.0, 0, 0.44, 3.8, 11.2, palette.adobe);
    box(worldMesh, 0, 4.03, 0, 12.3, 0.22, 11.2, palette.darkWood);

    // Second storey, slightly narrower than the storm-resistant base.
    box(worldMesh, 0, 6.02, 5.30, 10.6, 3.75, 0.4, palette.adobeLight);
    box(worldMesh, -5.28, 6.02, 0, 0.4, 3.75, 10.3, palette.adobeLight);
    box(worldMesh, 5.28, 6.02, 0, 0.4, 3.75, 10.3, palette.adobeLight);
    box(worldMesh, -3.73, 6.02, -5.22, 3.1, 3.75, 0.4, palette.adobeLight);
    box(worldMesh, 3.73, 6.02, -5.22, 3.1, 3.75, 0.4, palette.adobeLight);
    box(worldMesh, 0, 6.02, -5.22, 4.15, 3.75, 0.4, palette.adobeLight);
    box(worldMesh, 0, 8.00, 0, 11.4, 0.2, 10.8, palette.roof);

    // Gabled lantern-room cap and two broad roof planes.
    const frontPeak = [0, 10.4, -2.1];
    const backPeak = [0, 10.4, 2.1];
    const eaveFL = [-2.15, 8.1, -2.1], eaveFR = [2.15, 8.1, -2.1];
    const eaveBL = [-2.15, 8.1, 2.1], eaveBR = [2.15, 8.1, 2.1];
    quad(worldMesh, eaveFL, frontPeak, backPeak, eaveBL, palette.roof);
    quad(worldMesh, frontPeak, eaveFR, eaveBR, backPeak, palette.roof);
    triangle(worldMesh, eaveFL, eaveFR, frontPeak, palette.adobe);
    triangle(worldMesh, eaveBR, eaveBL, backPeak, palette.adobe);
    box(worldMesh, 0, 9.12, 0, 2.7, 1.9, 2.5, palette.roof);
    box(worldMesh, 0, 9.15, -1.3, 1.45, 1.2, 0.15, palette.litWindow);
    box(worldMesh, 0, 9.15, 1.3, 1.45, 1.2, 0.15, palette.window);

    // Deep-set colored windows catch the last desert light.
    for (const x of [-4.65, -2.35, 2.35, 4.65]) {
      box(worldMesh, x, 2.25, -6.015, 1.05, 1.5, 0.07, palette.window);
      box(worldMesh, x, 6.10, -5.445, 1.15, 1.45, 0.07, palette.litWindow);
      box(worldMesh, x, 5.98, -5.97, 0.07, 1.8, 0.12, palette.wood);
    }
    for (const x of [-4.2, 4.2]) {
      box(worldMesh, x, 2.3, 6.015, 1.25, 1.4, 0.08, palette.window);
    }
    box(worldMesh, 0, 0.02, -5.48, 1.7, 3.2, 0.16, palette.wood);
    box(worldMesh, -1.70, 1.6, -4.78, 0.12, 2.95, 1.55, palette.wood);

    // A lived-in operations room: desk, radio, map, cot, stove, and typewriter.
    box(worldMesh, 2.6, 0.95, -1.0, 3.6, 0.18, 1.5, palette.wood);
    for (const x of [1.1,4.1]) for (const z of [-1.5,-0.5]) box(worldMesh,x,0.48,z,0.11,0.95,0.11,palette.darkWood);
    box(worldMesh, 3.1, 1.22, -1.25, 1.0, 0.35, 0.55, palette.teal);
    for (let key = 0; key < 5; key++) box(worldMesh, 2.72 + key * 0.16, 1.42, -1.32, 0.09, 0.045, 0.12, palette.litWindow);
    box(worldMesh, 0.0, 2.42, 5.49, 3.5, 1.5, 0.05, [0.69,0.61,0.45]);
    for (let line = 0; line < 5; line++) box(worldMesh, 0.0, 2.9 - line * 0.23, 5.44, 2.9, 0.025, 0.035, palette.teal);
    box(worldMesh, -3.4, 0.7, 1.8, 2.6, 0.7, 1.2, palette.wood);
    box(worldMesh, -3.4, 1.1, 1.8, 2.8, 0.18, 1.35, [0.72,0.58,0.42]);
    box(worldMesh, -4.8, 0.58, -2.4, 1.45, 1.05, 1.2, palette.roof);
    box(worldMesh, -4.8, 1.12, -2.4, 1.5, 0.12, 1.25, palette.adobeLight);

    // Mast, anemometer cups, and a lightning rod on the lantern tower.
    cylinder(worldMesh, 8.4, 1.8, 0.0, 0.16, 15.5, palette.roof, 7, 0.09);
    box(worldMesh, 8.4, 15.5, 1.8, 2.8, 0.10, 0.10, palette.teal);
    box(worldMesh, 8.4, 15.5, 1.8, 0.10, 0.10, 2.8, palette.teal);
    cylinder(worldMesh, 0, 0, 10.35, 0.045, 2.4, palette.roof, 6, 0.012);
  }

  function buildCanyon() {
    let seed = 7319;
    const random = () => { seed = (seed * 16807) % 2147483647; return (seed - 1) / 2147483646; };
    for (let i = 0; i < 34; i++) {
      const angle = random() * Math.PI * 2;
      const distance = 20 + random() * 92;
      const x = Math.cos(angle) * distance;
      const z = Math.sin(angle) * distance;
      if (Math.abs(x) < 14 && z < 24 && z > -39) continue;
      const size = 0.65 + random() * 0.8;
      const height = 0.9 + random() * 1.4;
      const cactusColor = i % 3 ? palette.cactus : palette.cactusLight;
      cylinder(worldMesh, x, z, 0.01, size * 0.20, height, cactusColor, 7, size * 0.16);
      if (i % 2 === 0) {
        cylinder(worldMesh, x + size * 0.32, z, height * 0.42, size * 0.15, height * 0.42, cactusColor, 6, size * 0.13);
        box(worldMesh, x + size * 0.32, height * 0.4, z, size * 0.30, size * 0.24, size * 0.30, cactusColor);
        cylinder(worldMesh, x - size * 0.3, z + size * 0.05, height * 0.58, size * 0.13, height * 0.30, cactusColor, 6, size * 0.11);
        box(worldMesh, x - size * 0.3, height * 0.55, z + size * 0.05, size * 0.27, size * 0.22, size * 0.27, cactusColor);
      }
      if (i % 3 === 0) {
        const rockSize = 0.6 + random() * 1.2;
        box(worldMesh, x + 1.0, rockSize * 0.3, z + 1.3, rockSize, rockSize * 0.6, rockSize * 0.7, palette.rock);
      }
    }
    // Telegraph poles trace the road toward the distant settlement.
    for (let i = 0; i < 9; i++) {
      const z = -55 - i * 8;
      box(worldMesh, -6.5, 4.0, z, 0.18, 8.0, 0.18, palette.wood);
      box(worldMesh, -6.5, 7.8, z, 4.0, 0.16, 0.16, palette.wood);
      for (const x of [-8.1,-6.5,-4.9]) cylinder(worldMesh,x,z,7.8,0.055,0.75,palette.teal,6,0.045);
    }
  }

  function buildStorm() {
    // A faceted mesocyclone, dusty funnel, and floating debris in the storm's local space.
    for (let layer = 0; layer < 6; layer++) {
      const y = 12 + layer * 1.8;
      const radius = 10 - layer * 0.75;
      cylinder(stormMesh, 0, 0, y, radius, 2.0, layer % 2 ? palette.storm : palette.stormLight, 9, radius * 0.94);
    }
    const rings = [
      {y:0.1,r:1.6},{y:3.0,r:2.1},{y:7.0,r:3.8},{y:12.0,r:6.7},{y:17.0,r:9.5}
    ];
    for (let level = 0; level < rings.length - 1; level++) {
      const lower = rings[level], upper = rings[level + 1], segments = 9;
      for (let i = 0; i < segments; i++) {
        const a = i * Math.PI * 2 / segments, b = (i + 1) * Math.PI * 2 / segments;
        const point = (ring, angle) => [Math.cos(angle) * ring.r, ring.y, Math.sin(angle) * ring.r];
        const sideColor = (i + level) % 2 ? palette.storm : palette.stormLight;
        quad(stormMesh, point(lower,a), point(lower,b), point(upper,b), point(upper,a), sideColor);
      }
    }
    for (let i = 0; i < 7; i++) {
      const angle = i * 2.399;
      sphere(stormMesh, Math.cos(angle) * (3 + i % 2), 1 + i % 3, Math.sin(angle) * (3 + i % 2),
        0.7 + (i % 3) * 0.25, 0.45 + (i % 2) * 0.2, 0.55, palette.rock, 4, 6);
    }
  }

  buildTerrain();
  buildStation();
  buildCanyon();
  buildStorm();
  const staticBuffer = bufferMesh(worldMesh, gl.STATIC_DRAW);
  const stormBuffer = bufferMesh(stormMesh, gl.STATIC_DRAW);

  const camera = { x: 0, y: 1.68, z: -38, yaw: 0, pitch: -0.025, height: 1.68 };
  const keys = new Set();
  let pointerCaptured = false;

  function normalize(v) {
    const length = Math.hypot(v[0], v[1], v[2]) || 1;
    return [v[0] / length, v[1] / length, v[2] / length];
  }
  function dot(a, b) { return a[0]*b[0] + a[1]*b[1] + a[2]*b[2]; }
  function cross(a,b) { return [a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]]; }
  function perspective(fov, aspect, near, far) {
    const f = 1 / Math.tan(fov / 2), range = 1 / (near - far);
    return new Float32Array([
      f/aspect,0,0,0,
      0,f,0,0,
      0,0,(far+near)*range,-1,
      0,0,2*far*near*range,0
    ]);
  }
  function lookAt(eye, target, up) {
    const forward = normalize([target[0]-eye[0],target[1]-eye[1],target[2]-eye[2]]);
    const right = normalize(cross(up,forward));
    const cameraUp = cross(forward,right);
    return new Float32Array([
      right[0],cameraUp[0],-forward[0],0,
      right[1],cameraUp[1],-forward[1],0,
      right[2],cameraUp[2],-forward[2],0,
      -dot(right,eye),-dot(cameraUp,eye),dot(forward,eye),1
    ]);
  }
  function multiply(a,b) {
    const out = new Float32Array(16);
    for(let column=0;column<4;column++){
      for(let row=0;row<4;row++){
        out[column*4+row]=a[row]*b[column*4]+a[4+row]*b[column*4+1]+a[8+row]*b[column*4+2]+a[12+row]*b[column*4+3];
      }
    }
    return out;
  }
  function identity() {
    return new Float32Array([1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1]);
  }
  function translation(x,y,z) {
    const matrix=identity();matrix[12]=x;matrix[13]=y;matrix[14]=z;return matrix;
  }

  function resize() {
    const ratio = Math.min(window.devicePixelRatio || 1, 1.75);
    const width = Math.max(1, Math.round(canvas.clientWidth * ratio));
    const height = Math.max(1, Math.round(canvas.clientHeight * ratio));
    if (canvas.width !== width || canvas.height !== height) {
      canvas.width = width;
      canvas.height = height;
      gl.viewport(0, 0, width, height);
    }
  }

  function bindBuffer(mesh) {
    gl.bindBuffer(gl.ARRAY_BUFFER, mesh.buffer);
    const stride = 9 * Float32Array.BYTES_PER_ELEMENT;
    gl.enableVertexAttribArray(attributes.position);
    gl.vertexAttribPointer(attributes.position, 3, gl.FLOAT, false, stride, 0);
    gl.enableVertexAttribArray(attributes.normal);
    gl.vertexAttribPointer(attributes.normal, 3, gl.FLOAT, false, stride, 3 * Float32Array.BYTES_PER_ELEMENT);
    gl.enableVertexAttribArray(attributes.color);
    gl.vertexAttribPointer(attributes.color, 3, gl.FLOAT, false, stride, 6 * Float32Array.BYTES_PER_ELEMENT);
  }

  function render(storm, progress) {
    resize();
    const aspect = canvas.width / Math.max(1,canvas.height);
    const direction = [
      Math.sin(camera.yaw) * Math.cos(camera.pitch),
      Math.sin(camera.pitch),
      Math.cos(camera.yaw) * Math.cos(camera.pitch)
    ];
    const view = lookAt(
      [camera.x,camera.y,camera.z],
      [camera.x+direction[0],camera.y+direction[1],camera.z+direction[2]],
      [0,1,0]
    );
    const vp = multiply(perspective(Math.PI/3.0,aspect,0.1,380),view);
    gl.enable(gl.DEPTH_TEST);
    gl.disable(gl.CULL_FACE);
    gl.clearColor(0,0,0,0);
    gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
    gl.useProgram(program);
    gl.uniformMatrix4fv(uniforms.viewProjection,false,vp);
    gl.uniform3f(uniforms.camera,camera.x,camera.y,camera.z);
    gl.uniform3f(uniforms.sunDirection,-0.42,0.83,-0.37);
    gl.uniform3f(uniforms.fogColor,0.66,0.62,0.55);
    bindBuffer(staticBuffer);
    gl.uniformMatrix4fv(uniforms.model,false,identity());
    gl.drawArrays(gl.TRIANGLES,0,staticBuffer.count);

    if (storm) {
      const travel = Math.min(progress,1);
      const sx = storm.x * 2.8 + storm.dx * travel * 0.95;
      const sz = storm.y * 2.8 + storm.dy * travel * 0.95;
      bindBuffer(stormBuffer);
      const spin = travel * 2.2;
      const model = translation(sx,0,sz);
      model[0]=Math.cos(spin);model[2]=-Math.sin(spin);
      model[8]=Math.sin(spin);model[10]=Math.cos(spin);
      gl.uniformMatrix4fv(uniforms.model,false,model);
      gl.drawArrays(gl.TRIANGLES,0,stormBuffer.count);
    }
  }

  function insideBuilding(x,z) {
    return Math.abs(x) < 5.82 && z > -5.12 && z < 5.55;
  }

  function canMove(x,z) {
    const wasInside = insideBuilding(camera.x,camera.z);
    const isInside = insideBuilding(x,z);
    if (wasInside && !isInside) {
      return Math.abs(camera.x) < 1.15 && z < -5.12 && x > -6.5 && x < 6.5;
    }
    if (!wasInside && isInside) {
      return Math.abs(x) < 1.15 && camera.z < -5.12;
    }
    const touchingStructure = Math.abs(x) < 6.65 && z > -6.3 && z < 6.3;
    const enteringDoorway = Math.abs(x) < 1.15 && z > -6.3 && z <= -5.12;
    if (touchingStructure && !isInside) return enteringDoorway;
    return Math.abs(x) < 137 && Math.abs(z) < 137;
  }

  function update(state, deltaSeconds) {
    const dt = Math.min(deltaSeconds,0.05);
    if (!state.started || state.ended) {
      keys.clear();
      return;
    }
    const forwardX = Math.sin(camera.yaw), forwardZ = Math.cos(camera.yaw);
    const rightX = Math.cos(camera.yaw), rightZ = -Math.sin(camera.yaw);
    let moveX = 0, moveZ = 0;
    if (keys.has("w")) { moveX += forwardX; moveZ += forwardZ; }
    if (keys.has("s")) { moveX -= forwardX; moveZ -= forwardZ; }
    if (keys.has("d")) { moveX += rightX; moveZ += rightZ; }
    if (keys.has("a")) { moveX -= rightX; moveZ -= rightZ; }
    const length = Math.hypot(moveX,moveZ);
    if (length > 0) {
      const speed = keys.has("shift") ? 13 : 7.5;
      const step = speed * dt / length;
      const nextX = camera.x + moveX * step;
      const nextZ = camera.z + moveZ * step;
      if (canMove(nextX,camera.z)) camera.x=nextX;
      if (canMove(camera.x,nextZ)) camera.z=nextZ;
    }
  }

  function look(movementX,movementY) {
    camera.yaw += movementX * 0.0022;
    camera.pitch = Math.max(-1.25,Math.min(1.15,camera.pitch-movementY*0.002));
  }

  canvas.addEventListener("click", () => {
    if (!document.pointerLockElement && canvas.requestPointerLock) {
      try {
        const result = canvas.requestPointerLock();
        if (result && result.catch) result.catch(() => {});
      } catch (_) {
        // Dragging the scene still provides mouse look if pointer lock is unavailable.
      }
    }
  });
  canvas.addEventListener("mousemove", (event) => {
    if (document.pointerLockElement === canvas || event.buttons === 1) look(event.movementX,event.movementY);
  });
  document.addEventListener("pointerlockchange", () => {
    pointerCaptured = document.pointerLockElement === canvas;
    const prompt = document.getElementById("lookPrompt");
    if (prompt) prompt.textContent = pointerCaptured
      ? "MOUSE LOOK ACTIVE  ·  ESC TO RELEASE"
      : "CLICK SCENE FOR MOUSE LOOK  ·  WASD TO WALK";
  });
  window.addEventListener("keydown", (event) => {
    const key = event.key.toLowerCase();
    if (["w","a","s","d","shift"].includes(key)) keys.add(key);
  });
  window.addEventListener("keyup", (event) => keys.delete(event.key.toLowerCase()));
  window.addEventListener("blur", () => keys.clear());
  window.addEventListener("resize", resize);

  function reset() {
    camera.x=0;camera.y=1.68;camera.z=-38;camera.yaw=0;camera.pitch=-0.025;
    keys.clear();
    if (document.pointerLockElement === canvas && document.exitPointerLock) document.exitPointerLock();
  }

  window.StationWorld = { render, update, reset, getPosition: () => ({...camera}), isPointerCaptured: () => pointerCaptured };
  resize();
})();
