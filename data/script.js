async function resetWiFi() {
    const name = document.getElementById('name').value;

    const ssid = document.getElementById('ssid').value;
    const password = document.getElementById('password').value;
    
    const hue = document.getElementById('hue').value;
    const saturation = document.getElementById('saturation').value;
    const brightness = document.getElementById('brightness').value;

    const response = await fetch("/reset_wifi");
    if (response.ok) {
        alert('WiFi has been reset!');
    } else {
        alert('Failed to reset WiFi');
    }
}

async function getTemperature() {
    const response = await fetch('/get_sensors');
    if (response.ok) {
        const data = await response.json();
        document.getElementById('temperature').innerText = `Temperature: ${data.temp} °C`;
    } else {
        alert('Failed to get temperature');
    }
}

async function getName() {
    const response = await fetch('/get_name');
    if (response.ok) {
        const data = await response.json();
        document.getElementById('nameResult').innerText = `Name: ${data.name}`;
    } else {
        alert('Failed to get name');
    }
}

async function getLEDParams() {
    const response = await fetch('/get_led_params');
    if (response.ok) {
        const data = await response.json();
        document.getElementById('ledParams').innerText = `Brightness: ${data.brightness}, Hue: ${data.hue}, Saturation: ${data.saturation}`;
    } else {
        alert('Failed to get LED params');
    }
}

async function setName() {
    const name = document.getElementById('name').value;

    const response = await fetch(`/set_name?name=${name}`);
    if (response.ok) {
        alert('Name has been set!');
    } else {
        alert('Failed to set name');
    }
}

async function setLEDParams() {
    const brightness = document.getElementById('brightness').value;
    const hue = document.getElementById('hue').value;
    const saturation = document.getElementById('saturation').value;

    const response = await fetch(`/led?brig=${brightness}&h=${hue}&s=${saturation}`);
    if (response.ok) {
        alert('LED parameters have been set!');
    } else {
        alert('Failed to set LED parameters');
    }
}
