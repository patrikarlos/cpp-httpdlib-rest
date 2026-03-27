const express = require('express');
const app = express();

// Increase request size limits (important for /upload)
app.use(express.raw({ type: '*/*', limit: '100mb' }));

// Printable characters
const CHARSET = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~ ";

// Generate random printable data
function randomData(len) {
    let out = '';
    const n = CHARSET.length;
    for (let i = 0; i < len; i++) {
        out += CHARSET.charAt(Math.floor(Math.random() * n));
    }
    return out;
}

// ------------------------------------------------------------
// /test
// ------------------------------------------------------------
app.get('/test', (req, res) => {
    res.type('text/plain').send('OK\n');
});

// ------------------------------------------------------------
// /health
// ------------------------------------------------------------
app.get('/health', (req, res) => {
    res.type('text/plain').send('healthy\n');
});

// ------------------------------------------------------------
// /data  (128 bytes to 1 MiB)
// ------------------------------------------------------------
app.get('/data', (req, res) => {
    const size = Math.floor(128 + Math.random() * (1024 * 1024 - 128));
    res.type('text/plain').send(randomData(size));
});

// ------------------------------------------------------------
// /data/:size
// ------------------------------------------------------------
app.get('/data/:size', (req, res) => {
    const requested = parseInt(req.params.size, 10);
    const MAX_SIZE = 1024 * 1024;

    if (requested > MAX_SIZE) {
        return res.status(400).send("Requested size exceeds 1 MiB\n");
    }

    res.type('text/plain').send(randomData(requested));
});

// ------------------------------------------------------------
// POST /upload
// ------------------------------------------------------------
app.post('/upload', (req, res) => {
    const bytes = req.body.length || 0;
    res.type('text/plain').send(`Received bytes: ${bytes}\n`);
});

// ------------------------------------------------------------
// PUT /upload
// ------------------------------------------------------------
app.put('/upload', (req, res) => {
    const bytes = req.body.length || 0;
    res.type('text/plain').send(`Received bytes: ${bytes}\n`);
});

// ------------------------------------------------------------
// Start the server
// ------------------------------------------------------------
const PORT = 8082;
app.listen(PORT, () => {
    console.log(`Express server running on http://127.0.0.1:${PORT}`);
});
