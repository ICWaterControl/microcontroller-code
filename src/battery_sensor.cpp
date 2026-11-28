/**
 * @file battery_sensor.cpp
 * @brief Implementação da classe FuelGauge.
 * @details Contém a lógica de inicialização I2C, leitura de SOC/voltagem
 *          e modo sleep do fuel gauge MAX1704x.
 */

#include "../include/battery_sensor.h"
#include <Arduino.h>

void FuelGauge::begin()
{
    Wire.begin(SDA_PIN, SCL_PIN);

    if (m_fuelGauge.begin() == false)
    {
        return;
    }

    (void)m_fuelGauge.quickStart();
}

void FuelGauge::sleep()
{
    m_fuelGauge.sleep();
    Wire.end();
}

void FuelGauge::lerDados(float &percentage, float &voltage)
{
    percentage = m_fuelGauge.getSOC();
    voltage = m_fuelGauge.getVoltage();

    Serial.printf("[BATTERY] Percentage: %.2f | Voltage: %.2f\n", percentage, voltage);
}
