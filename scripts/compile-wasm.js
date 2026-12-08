const { execSync } = require('child_process');
const path = require('path');

const isWindows = process.platform === 'win32';
const scriptFile = isWindows ? 'build-wasm.bat' : 'build-wasm.sh';
const scriptPath = path.join(__dirname, scriptFile);

console.log(`Running ${scriptFile}...`);
console.log('');

try {
  if (!isWindows) {
    // Make script executable on Unix-like systems
    execSync(`chmod +x "${scriptPath}"`, { stdio: 'inherit' });
  }
  
  execSync(isWindows ? `"${scriptPath}"` : scriptPath, { 
    stdio: 'inherit',
    cwd: path.join(__dirname, '..')
  });
} catch (error) {
  console.error('Compilation failed!');
  process.exit(1);
}
