# Especificación de Requisitos de Software (SRS)
## Analizador de gastos personales — versión de consola en C

**Versión:** 1.0  
**Estado:** Borrador académico basado en la implementación de consola  
**Fecha:** [completar]  
**Equipo:** [completar integrantes]

> Este documento describe la versión sencilla del programa en C entregada junto con este proyecto. No afirma que se haya realizado una entrevista real. El anexo contiene preguntas para aplicar a una persona stakeholder; debe completarse con respuestas reales del equipo.

## 1. Introducción

### 1.1 Propósito
Definir las funciones, restricciones y condiciones de aceptación del Analizador de gastos personales. El documento sirve como referencia para diseñar, implementar y probar el programa.

### 1.2 Contexto
Una persona puede registrar ingresos y gastos de manera irregular y después tener dificultad para conocer cuánto dinero ha recibido, cuánto ha gastado y cuál es la diferencia entre ambos. El sistema ofrece un registro manual básico y un resumen general desde una aplicación de consola.

### 1.3 Convenciones
- **RF:** requerimiento funcional.
- **RNF:** requerimiento no funcional.
- Los montos se manejan como números positivos y se muestran con dos decimales.
- En el programa, el tipo de movimiento se representa con `1` para ingreso y `2` para gasto.

## 2. Descripción del problema

El seguimiento manual de movimientos puede dificultar la consulta del total de ingresos y gastos. También puede ser complicado comparar los gastos acumulados con una cantidad máxima definida por el usuario. Se requiere un programa pequeño que permita capturar movimientos, consultarlos y obtener un balance general.

La versión documentada guarda los movimientos en un archivo local de texto. El registro no se conecta con bancos ni obtiene información automáticamente.

## 3. Objetivos y alcance

### 3.1 Objetivo general
Desarrollar un programa de consola en C que permita registrar ingresos y gastos, consultar los movimientos, calcular un resumen general y comparar los gastos acumulados con un presupuesto global definido por el usuario.

### 3.2 Objetivos específicos
- Registrar movimientos con tipo, categoría y monto.
- Mostrar el historial de movimientos guardados.
- Calcular ingresos, gastos y balance.
- Permitir configurar un presupuesto máximo de gastos.
- Comparar los gastos acumulados con el presupuesto.
- Guardar y cargar movimientos desde un archivo local.

### 3.3 Dentro del alcance
- Aplicación de consola escrita en lenguaje C.
- Captura manual de movimientos.
- Categoría escrita por el usuario.
- Resumen acumulado de todos los movimientos cargados.
- Un presupuesto global durante la ejecución.
- Persistencia de movimientos en `movimientos.txt`.

### 3.4 Fuera del alcance y limitaciones conocidas
- Conexión con bancos, tarjetas o servicios externos.
- Asesoría financiera, recomendaciones de inversión o decisiones automáticas.
- Registro de fecha y hora.
- Filtros por día, semana o mes.
- Presupuestos separados por categoría o por mes.
- Edición o eliminación individual de movimientos desde el menú.
- Interfaz gráfica y sincronización entre dispositivos.
- Persistencia del presupuesto entre ejecuciones: en esta versión se configura durante la sesión y no se guarda en el archivo.

## 4. Stakeholders

| Stakeholder | Responsabilidad o relación | Necesidad principal |
|---|---|---|
| Usuario final | Registra y consulta movimientos | Capturar información y conocer totales |
| Equipo de desarrollo | Analiza, diseña, programa y prueba | Requisitos claros y verificables |
| Docente/evaluador | Revisa el proceso y el producto | Evidencia de diseño, implementación y pruebas |

Las necesidades anteriores son una identificación inicial para el proyecto. El equipo debe confirmarlas o ajustarlas mediante investigación y entrevistas reales.

## 5. Requerimientos funcionales

| ID | Requerimiento | Verificación |
|---|---|---|
| RF-01 | El sistema deberá permitir registrar un movimiento como ingreso o gasto. | Capturar cada tipo y comprobar que aparece en el historial. |
| RF-02 | El sistema deberá solicitar una categoría no vacía para cada movimiento. | Intentar registrar una categoría vacía y comprobar que no se agrega el movimiento. |
| RF-03 | El sistema deberá aceptar únicamente montos numéricos mayores que cero. | Introducir texto, cero, un número negativo y un monto positivo. |
| RF-04 | El sistema deberá mostrar el historial de movimientos registrados, indicando tipo, categoría y monto. | Registrar dos movimientos y consultar el historial. |
| RF-05 | El sistema deberá calcular el total de ingresos, el total de gastos y el balance general. | Comparar los resultados con una suma manual de los movimientos de prueba. |
| RF-06 | El sistema deberá permitir configurar un presupuesto global de gastos y comparar contra él el total de gastos registrado. | Configurar un presupuesto y comprobar los mensajes cuando el total queda por debajo o lo supera. |
| RF-07 | El sistema deberá guardar los movimientos en `movimientos.txt` al elegir la opción de salida y cargarlos al iniciar una ejecución posterior. | Guardar, cerrar, volver a ejecutar y revisar el historial. |

**Regla de interpretación de menú:** la opción 1 o 2 abre la misma captura y el usuario selecciona el tipo de movimiento dentro de ella. Esta decisión corresponde a la implementación actual.

## 6. Requerimientos no funcionales

| ID | Requerimiento verificable | Condición de prueba |
|---|---|---|
| RNF-01 | El programa deberá compilar como aplicación de consola usando un compilador de C compatible con C99 o posterior. | Compilar con `gcc -std=c99 -Wall -Wextra analizador.c -o analizador` sin errores. |
| RNF-02 | El programa deberá validar las entradas numéricas y mostrar un mensaje cuando una entrada no sea válida. | Introducir letras en el menú y montos no numéricos; el programa deberá continuar solicitando datos sin cerrarse. |
| RNF-03 | El programa deberá limitar el registro a un máximo de 500 movimientos y comunicar cuando se alcance el límite. | Probar el límite de capacidad o revisar la condición de control en la función de registro. |
| RNF-04 | El programa deberá almacenar los movimientos en un archivo de texto local y reportar errores si no puede guardar. | Ejecutar el guardado en una ubicación sin permiso de escritura y observar el mensaje de error. |

## 7. Restricciones y reglas de dominio

1. El lenguaje de implementación es C y la interfaz obligatoria es de consola.
2. El programa utiliza un máximo de 500 movimientos en memoria.
3. Cada movimiento tiene un tipo, una categoría y un monto.
4. El tipo debe ser ingreso o gasto.
5. El monto debe ser mayor que cero.
6. La categoría no puede estar vacía.
7. El archivo de persistencia se llama `movimientos.txt` y se crea en el directorio desde el que se ejecuta el programa.
8. El balance se calcula como ingresos menos gastos.
9. El presupuesto configurado se compara con la suma de todos los gastos cargados; no se separa por periodo.

## 8. Criterios de aceptación

El producto se considerará aceptable para esta versión cuando:
- Se pueda compilar siguiendo las instrucciones del README.
- Se pueda registrar al menos un ingreso y un gasto con categoría y monto válido.
- Las entradas inválidas no provoquen que el programa termine inesperadamente.
- El historial muestre los movimientos capturados.
- El resumen presente totales correctos y el balance como ingresos menos gastos.
- La comparación indique correctamente si los gastos superan o no el presupuesto.
- Los movimientos se conserven después de cerrar y volver a ejecutar el programa, siempre que el archivo pueda escribirse y leerse.

## 9. Trazabilidad inicial

| Necesidad | Requerimientos relacionados | Funciones/módulos relacionados |
|---|---|---|
| Registrar entradas y salidas de dinero | RF-01, RF-02, RF-03 | `registrarMovimiento`, validación de entrada |
| Revisar los movimientos capturados | RF-04 | `mostrarMovimientos` |
| Conocer ingresos, gastos y diferencia | RF-05 | `mostrarResumen` |
| Controlar un límite general de gastos | RF-06 | `configurarPresupuesto`, `compararPresupuesto` |
| Conservar información entre ejecuciones | RF-07 | `guardarMovimientos`, `cargarMovimientos` |

## 10. Anexo A — Guía de entrevista para stakeholders

**Importante:** esta es una guía pendiente de aplicar; no representa una entrevista realizada ni respuestas reales. El equipo debe entrevistar a una persona que registre o consulte gastos y anexar sus respuestas, fecha y consentimiento para uso académico.

1. ¿Cómo registras actualmente tus ingresos y gastos?
2. ¿Qué información necesitas anotar cada vez que registras un movimiento?
3. ¿Qué dificultades has tenido al intentar saber cuánto gastaste en un periodo?
4. ¿Cómo organizas o identificas las categorías de tus gastos?
5. ¿Qué te gustaría consultar después de registrar varios movimientos?
6. ¿Cómo determinas el límite de gasto que deseas respetar?
7. ¿Qué errores suelen ocurrir al registrar o consultar esta información?
8. ¿Qué funciones serían indispensables y cuáles podrían dejarse para una versión futura?

**Registro de entrevista para completar**
- Fecha:
- Persona entrevistada / perfil (sin incluir datos personales innecesarios):
- Integrantes que realizaron la entrevista:
- Resumen de respuestas:
- Necesidades detectadas:
- Cambios propuestos a los requisitos:
- Decisiones del equipo y justificación:
