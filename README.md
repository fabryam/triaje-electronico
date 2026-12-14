# triaje-electronico
Proyecto de Ingeniería Biomédica que consiste en el diseño e implementación de un prototipo de triaje electrónico utilizando Arduino Uno. El sistema permite clasificar pacientes en tres niveles de prioridad (baja, media y alta) a partir de tres parámetros fisiológicos: frecuencia cardíaca (FC), saturación de oxígeno (SpO₂) y temperatura corporal.

La clasificación se realiza mediante criterios de severidad, considerando el parámetro más alterado para determinar la prioridad del paciente. Los resultados se muestran en una pantalla LCD y mediante indicadores LED.

Características principales:
- Generación de valores de frecuencia cardíaca (40–140 lpm) y saturación de oxígeno (80–100 %) de forma aleatoria.
- Ingreso manual de temperatura corporal (34–42 °C) mediante pulsadores.
- Clasificación automática en tres niveles de prioridad.
- Visualización de resultados en una pantalla LCD 16×2.
- Indicadores LED para cada nivel de prioridad: Verde: prioridad baja | Amarillo: prioridad media | Rojo: prioridad alta.
- Registro y consulta de hasta 10 pacientes.
- Conteo de pacientes según su categoría de triaje.

Tecnologías y herramientas:
- Lenguaje: C++ (Arduino).
- Microcontrolador: Arduino Uno (ATmega328P).
- Simulación: Tinkercad Circuits.
- Entorno de desarrollo: Arduino IDE.

Funcionamiento:
1. El sistema genera valores de frecuencia cardíaca y saturación de oxígeno.
2. El usuario ingresa la temperatura corporal mediante los pulsadores.
3. Arduino evalúa los tres parámetros según los umbrales de severidad establecidos.
4. Se determina el nivel de prioridad considerando el parámetro más alterado.
5. La clasificación se muestra en la pantalla LCD y mediante el LED correspondiente.
6. Los datos del paciente se almacenan en arreglos, permitiendo consultar los registros y el número de pacientes por categoría.

Resultados:
- El prototipo fue simulado en Tinkercad e implementado físicamente, verificando el funcionamiento de sus componentes y del algoritmo de clasificación.
- Se realizaron 20 pruebas de clasificación, obteniendo una concordancia del 100 % (20/20) entre los resultados esperados y los mostrados por el sistema.
- Asimismo, se verificó el almacenamiento y la consulta de registros de pacientes.

Limitaciones y mejoras futuras:
- Incorporar sensores biomédicos reales para medir los signos vitales.
- Implementar memoria no volátil (EEPROM) para conservar los registros.
- Ampliar los criterios de evaluación incorporando síntomas clínicos.
- Validar los criterios de clasificación con asesoría de profesionales de salud.

Autor: Fabricio Yamunaqué Córdova | Universidad Peruana de Ciencias Aplicadas (UPC) | Ciclo 2026-II
