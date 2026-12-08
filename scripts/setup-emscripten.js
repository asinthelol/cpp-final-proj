const { execSync } = require('child_process');
const fs = require('fs');
const path = require('path');

const emsdkPath = path.join(__dirname, '..', 'emsdk');
const isWindows = process.platform === 'win32';

function runCommand(command, cwd = process.cwd()) {
  try {
    execSync(command, { stdio: 'inherit', cwd });
    return true;
  } catch (error) {
    return false;
  }
}

function checkEmscripten() {
  try {
    execSync(isWindows ? 'where emcc' : 'which emcc', { stdio: 'ignore' });
    console.log('Emscripten already installed and in PATH');
    return true;
  } catch {
    return false;
  }
}

function installEmscripten() {
  console.log('Installing Emscripten...');
  
  // Check if emsdk already exists
  if (fs.existsSync(emsdkPath)) {
    console.log('emsdk directory found, updating...');
  } else {
    console.log('Cloning Emscripten SDK...');
    if (!runCommand('git clone https://github.com/emscripten-core/emsdk.git emsdk')) {
      console.error('Failed to clone emsdk');
      return false;
    }
  }

  console.log('Installing latest Emscripten...');
  const emsdkCmd = isWindows ? 'emsdk.bat' : './emsdk';
  
  if (!runCommand(`${emsdkCmd} install latest`, emsdkPath)) {
    console.error('Failed to install Emscripten');
    return false;
  }

  console.log('Activating Emscripten...');
  if (!runCommand(`${emsdkCmd} activate latest`, emsdkPath)) {
    console.error('Failed to activate Emscripten');
    return false;
  }

  console.log('Emscripten installed successfully!');
  console.log('');
  console.log('Note: You may need to run the activation command in your terminal:');
  if (isWindows) {
    console.log('  .\\emsdk\\emsdk_env.bat');
  } else {
    console.log('  source ./emsdk/emsdk_env.sh');
  }
  
  return true;
}

// Main
if (checkEmscripten()) {
  process.exit(0);
}

console.log('Emscripten not found in PATH. Installing locally...');
console.log('');

if (installEmscripten()) {
  console.log('');
  console.log('Setup complete! Now run: npm run compile:wasm');
  process.exit(0);
} else {
  console.log('');
  console.log('Setup failed. Please install Emscripten manually.');
  console.log('See: https://emscripten.org/docs/getting_started/downloads.html');
  process.exit(1);
}
