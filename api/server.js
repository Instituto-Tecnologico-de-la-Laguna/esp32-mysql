const express = require("express");
const mysql   = require("mysql2/promise");

const app  = express();
app.use(express.json());

const pool = mysql.createPool({
  host:     "mysql_temperaturas",   // o la IP del contenedor si es externo
  port:      3306,
  user:     "iot_user",
  password: "iot_pass",
  database: "iot_db",
});

app.post("/temperatura", async (req, res) => {
  const { dispositivo, temperatura, humedad } = req.body;

  if (!dispositivo || temperatura === undefined) {
    return res.status(400).json({ error: "Faltan campos requeridos" });
  }

  try {
    await pool.execute(
      "INSERT INTO temperaturas (dispositivo, temperatura, humedad) VALUES (?, ?, ?)",
      [dispositivo, temperatura, humedad ?? null]
    );
    console.log(`[${new Date().toISOString()}] ${dispositivo} → ${temperatura}°C`);
    res.json({ ok: true });
  } catch (err) {
    console.error(err);
    res.status(500).json({ error: "Error en base de datos" });
  }
});

app.listen(3000, () => console.log("API escuchando en puerto 3000"));