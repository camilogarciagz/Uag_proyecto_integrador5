# Analizador de gastos personales

Programa académico de consola desarrollado en C para registrar ingresos y gastos, consultar un historial, calcular un balance general y comparar los gastos acumulados con un presupuesto global.

## Archivos

- `analizador.c`: implementación del programa.
- `analizador.h`: definiciones, constantes y prototipos.
- `SRS.md`: especificación de requisitos de software.
- `DISENO.md`: arquitectura, módulos, datos y diagramas UML.
- `README.md`: instrucciones de compilación y uso.
- `movimientos.txt`: se crea automáticamente al guardar los movimientos.

## Requisitos

- GCC u otro compilador compatible con C99.
- Terminal o consola.
- Permiso de lectura y escritura en la carpeta donde se ejecuta el programa.

## Compilación

En Linux, macOS o Windows con GCC:

```bash
gcc -std=c99 -Wall -Wextra analizador.c -o analizador
```

En Linux/macOS, ejecutar:

```bash
./analizador
```

En Windows:

```bash
analizador.exe
```

## Uso

El programa presenta un menú con estas opciones:

1. Registrar ingreso.
2. Registrar gasto.
3. Mostrar movimientos.
4. Mostrar resumen.
5. Configurar presupuesto de gastos.
6. Comparar gastos con presupuesto.
7. Guardar y salir.

Al registrar un movimiento se solicita el tipo, la categoría y el monto. El monto debe ser numérico y mayor que cero. La categoría no puede quedar vacía.

Al elegir guardar y salir, los movimientos se escriben en `movimientos.txt`. En la siguiente ejecución, el programa intenta cargar ese archivo automáticamente. Si el archivo todavía no existe, el programa inicia sin movimientos.

## Ejemplo de prueba manual

1. Ejecuta el programa.
2. Selecciona registrar movimiento y captura un ingreso de categoría `Trabajo` por `10000`.
3. Registra un gasto de categoría `Transporte` por `500`.
4. Consulta el resumen. El resultado esperado es ingresos `$10000.00`, gastos `$500.00` y balance `$9500.00`.
5. Configura un presupuesto de `$2000`.
6. Compara el presupuesto. El programa debe indicar que quedan `$1500.00`.
7. Selecciona guardar y salir.
8. Ejecuta otra vez y consulta el historial para comprobar que los movimientos se conservaron.

## Datos y formato de almacenamiento

El archivo `movimientos.txt` contiene una línea por movimiento con el formato:

```text
tipo|categoria|monto
```

Ejemplo:

```text
1|Trabajo|10000.00
2|Transporte|500.00
```

`1` representa ingreso y `2` representa gasto.

## Alcance y limitaciones

- Es una aplicación de consola; no incluye interfaz gráfica.
- No se conecta a bancos ni importa movimientos automáticamente.
- No guarda fechas, por lo que no permite filtrar por mes o por otro periodo.
- El presupuesto es global para todos los gastos cargados y solo permanece durante la ejecución actual.
- No permite editar o eliminar un movimiento individual.
- El programa admite hasta 500 movimientos.
- Es una herramienta de registro y cálculo básico; no ofrece asesoría financiera.

## Documentación

Consulta `SRS.md` para los requerimientos y criterios de aceptación. Consulta `DISENO.md` para la arquitectura, responsabilidades, estructura de datos y diagramas UML.

## Nota académica

El anexo de entrevista del SRS es una guía para aplicar a un stakeholder. Debe completarse con una entrevista real del equipo; no debe presentarse como una entrevista ya realizada.
