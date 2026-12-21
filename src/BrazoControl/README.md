# Módulo brazo sujetador

Control para dos servomotores basado en Arduino (nanoatmega 328). Hecho con PlaformIO.

## Pinout
- +5V -> 5V
- GND
- D2 -> PLC (Salida que activa el brazo). Se activa con un estado HIGH y se desactiva con un LOW.
- D13 -> Puede entrar al plc en lugar del fc. Se activa cuando el sistema ya está asegurado.
- D10 -> señal servo derecho (naranja)
- D9 -> señal servo izquierdo (naranja)

## Conexión

servos:
- Marrón: GND
- Rojo: VCC
- Naranja: Señal