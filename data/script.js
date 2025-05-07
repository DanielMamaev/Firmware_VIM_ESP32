// Set name of device
async function setName() {
    const name = document.getElementById('name').value;

    const response = await fetch(`/set_name?name=${name}`);
    if (response.ok) {
        alert('Name has been set!');
    } else {
        alert('Failed to set name');
    }
}

async function getName() {
    const response = await fetch('/get_name');
    if (response.ok) {
        const data = await response.json();
        const jsonString = JSON.stringify(data, null, 2);
        document.getElementById('nameResult').innerText = jsonString;
    } else {
        alert('Failed to get name');
    }
}

// LED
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

async function getLEDParams() {
    const response = await fetch('/get_led_params');
    if (response.ok) {
        const data = await response.json();
        document.getElementById('ledParams').innerText = `Hue: ${data.hue}, Saturation: ${data.saturation}, Brightness: ${data.brightness}`;
    } else {
        alert('Failed to get LED params');
    }
}

async function setTurnLeds(value) {
    const response = await fetch(`/turn_leds?state=${value}`);
    if (response.ok) {
        alert('Turn LED has been set!');
    } else {
        alert('Failed to set turn LED');
    }
}

async function setDelayLedParams() {
    const flash_delay = document.getElementById('flash_delay').value;
    const dark_delay = document.getElementById('dark_delay').value;

    const response = await fetch(`/delay_leds?flash_delay=${flash_delay}&dark_delay=${dark_delay}`);
    if (response.ok) {
        alert('Delay has been set!');
    } else {
        alert('Failed to set delay');
    }
}
async function setTurnDelayLed(flag) {
    const response = await fetch(`/delay_leds?state=${flag}`);
    if (response.ok) {
        if (flag==1) alert('Turn delay has been start!');
        if (flag==0) alert('Turn delay has been stop!');
    } else {
        alert('Failed to set turn delay');
    }
}


async function getDelayLedParams() {
    const response = await fetch('/get_delay_leds');
    if (response.ok) {
        const data = await response.json();
        let state = "State: "
        if (data.state==1) state+="On";
        else if (data.state==0) state+="Off";
        document.getElementById('delay_led_params').innerText = `Flash delay: ${data.flash_delay}, Dark delay: ${data.dark_delay}, ${state}`;
    } else {
        alert('Failed to get Delay LED params');
    }
}

async function getStateLeds() {
    const response = await fetch('/get_state_leds');
    if (response.ok) {
        const data = await response.json();
        let text = "State LEDs: ";
        if (data.state==1) text+="On";
        else if (data.state==0) text+="Off"

        document.getElementById('state_leds').innerText = text;
    } else {
        alert('Failed to get state LED');
    }
}


// Camera
async function setResolution() {
    const id = document.getElementById('resolution').value;

    const response = await fetch(`/set_resolution?id=${id}`);
    if (response.ok) {
        alert('Resolution has been set!');
    } else {
        alert('Failed to set resolution');
    }
}


// Test
async function getTemperature() {
    const response = await fetch('/get_sensors');
    if (response.ok) {
        const data = await response.json();
        document.getElementById('temperature').innerText = `Temperature: ${data.temp} °C`;
    } else {
        alert('Failed to get temperature');
    }
}

async function getImage() {
    fetch('/get_image')
        .then(response => response.blob())
        .then(blob => {
            const img = document.getElementById('capturedImage');
            img.src = URL.createObjectURL(blob);
        })
        .catch(error => console.error('Error:', error));
}

// Device
async function RestartDevice() {
    const response = await fetch("/restart_device");
    if (response.ok) {
        alert('Device has been reset!');
    } else {
        alert('Failed to reset device');
    }
}

async function resetWiFi() {
    const response = await fetch("/reset_wifi");
    if (response.ok) {
        alert('WiFi has been reset!');
    } else {
        alert('Failed to reset WiFi');
    }
}

async function updateFirmware() {
    window.location.href = '/update';
}