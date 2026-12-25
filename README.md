<div align="center">

# 🧠 SBR-FC

### Sistema Basado en Reglas con Factores de Certeza

**Un programa que razona aunque no esté seguro de la información que tiene**

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Windows](https://img.shields.io/badge/Windows-cmd-0078D6?style=for-the-badge)
![UMU](https://img.shields.io/badge/Universidad_de_Murcia-Sistemas_Inteligentes-B5121B?style=for-the-badge)

[¿Qué hace?](#-qué-hace) · [Pasos de ejecución](#-pasos-de-ejecución) · [Formato](#-formato) · [Salida](#-salida) · [Errores](#-errores) · [Ejemplo](#-ejemplo-completo-el-boxeador)

</div>

---

## 🎯 ¿Qué hace?

Imagina que eres entrenador de boxeo y quieres saber si a tu boxeador le falta resistencia. No lo sabes seguro, pero tienes **pistas**: sus golpes son lentos, se recupera bien entre asaltos...

Le das esas pistas al programa y te responde **cuánto puedes creértelo**, con un número entre -1 y 1 llamado **factor de certeza (FC)**:

| FC | Significado |
|:---:|---|
| 🟢 **1** | Certeza total de que es **cierto** |
| 🟡 **entre 0 y 1** | Creemos que es cierto. Cuanto más cerca de 1, más seguros estamos |
| ⚪ **0** | No hay información, no podemos concluir nada |
| 🟠 **entre -1 y 0** | Creemos que es falso. Cuanto más cerca de -1, más seguros estamos |
| 🔴 **-1** | Certeza total de que es **falso** |

### Las tres palabras que necesitas

| Palabra | Qué es | Ejemplo |
|---|---|---|
| 📘 **Base de conocimiento (BC)** | Un fichero con las **reglas** | *Si* está fatigado *entonces* le falta resistencia |
| 📗 **Base de hechos (BH)** | Un fichero con los **hechos**, es decir, lo que ya sabemos | Sus golpes son lentos |
| 🎯 **Objetivo** | Lo que queremos averiguar | ¿Le falta resistencia? |

```mermaid
flowchart LR
    BC["📘 BC<br/>las reglas"] --> P["🧠 SBR-FC"]
    BH["📗 BH<br/>los hechos y el objetivo"] --> P
    P --> S["📄 Salida<br/>el FC del objetivo"]
    style BC fill:#1f6feb,color:#ffffff,stroke:#1f6feb
    style BH fill:#238636,color:#ffffff,stroke:#238636
    style P fill:#8957e5,color:#ffffff,stroke:#8957e5
    style S fill:#bf4b00,color:#ffffff,stroke:#bf4b00
```

---

## 🚀 Pasos de ejecución

> [!WARNING]
> **¡ALERTA!** Estos pasos son para **Windows**. Además, los símbolos `<>` no deben escribirse: indican qué parte hay que sustituir por el valor o nombre correspondiente.

**1. Descargar y descomprimir.** En esta página, pulsa el botón verde **Code** y luego **Download ZIP**. Descomprime el archivo.

**2. Terminal.** Abre `cmd` y usa el comando `cd` para llegar a la carpeta que has descomprimido:

```
cd <dirección>
```

**3. Crear el programa.** Este paso convierte el código en `SBR-FC.exe` y lo guarda junto a las BC y BH. Solo se hace una vez y necesitas tener instalado `g++` (por ejemplo, con [MSYS2](https://www.msys2.org/)):

```
g++ -std=c++17 -static -o Prueba-A-Boxeo/SBR-FC.exe SBR-FC.cpp
```

**4. Ejecutar.** Entra en la carpeta de la prueba y ejecuta el programa. **Primero va la BC y después la BH**:

```
cd Prueba-A-Boxeo
SBR-FC.exe BC-A.txt BH-A.1.txt
```

**5. Salida.** Si todo ha ido bien, aparecerá este mensaje y tendrás un `.txt` nuevo en la carpeta con la solución:

```
Resultado guardado correctamente en el archivo Salida_BC-A.txt_BH-A.1.txt.txt
```

> [!TIP]
> Puedes probar varias bases de hechos a la vez. Escríbelas una detrás de otra:
> ```
> SBR-FC.exe BC-A.txt BH-A.1.txt BH-A.2.txt BH-A.3.txt BH-A.4.txt
> ```

> [!IMPORTANT]
> Para usar **pruebas propias**, guarda tus ficheros en la misma carpeta que `SBR-FC.exe` y escribe `SBR-FC.exe <nombre fichero BC> <nombre fichero BH>`

<details>
<summary>🐧 <b>¿Usas Linux o macOS?</b> Pulsa aquí</summary>

<br/>

Los ficheros de datos tienen saltos de línea de Windows, así que hay que convertirlos antes (tercera línea):

```
g++ -std=c++17 -o Prueba-A-Boxeo/SBR-FC SBR-FC.cpp
cd Prueba-A-Boxeo
perl -pi -e 's/\r$//' B*.txt
./SBR-FC BC-A.txt BH-A.1.txt
```

</details>

---

## 📝 Formato

> [!WARNING]
> **¡ALERTA!** Las palabras reservadas (`R`, `Si`, `Entonces`, `y`, `o`, `FC` y `Objetivo`) se pueden escribir en mayúsculas o en minúsculas. **El resto del formato debe seguirse de manera estricta**: comas, espacios y nombres de los hechos (`fatigado` y `Fatigado` son distintos).

### 📘 Base de conocimiento (BC)

```
3
R1: Si golpeLen o pasoEx Entonces fatigado, FC=0.7
R2: Si fatigado Entonces debRes, FC=0.9
R3: Si buenaRecu Entonces debRes, FC=-0.6
```

1. **Número de reglas:** la primera línea. Solo el número.
2. **Reglas:** una por línea, tantas como hayamos indicado.

Así se lee la primera regla: *si sus golpes son lentos **o** necesita un paso extra, **entonces** está fatigado, con una certeza de 0.7*.

| Tipo de regla | Cómo se escribe |
|---|---|
| Un solo antecedente | `R1: Si <hecho> Entonces <consecuente>, FC=0.5` |
| Varios con «y» (se cumplen todos) | `R1: Si <hecho> y <hecho> Entonces <consecuente>, FC=0.5` |
| Varios con «o» (basta con uno) | `R1: Si <hecho> o <hecho> Entonces <consecuente>, FC=0.5` |

> [!CAUTION]
> En una misma regla **no se pueden mezclar «y» y «o»**.

### 📗 Base de hechos (BH)

```
3
golpeLen, FC=0.7
pasoEx, FC=0.5
buenaRecu, FC=0.6
Objetivo
debRes
```

1. **Número de hechos:** la primera línea. Solo el número.
2. **Hechos:** uno por línea, con su FC.
3. **Palabra Objetivo:** se escribe tal cual.
4. **Objetivo:** lo que queremos averiguar.

### 🔢 Cómo escribir el FC

| ✅ Bien | ❌ Mal | Por qué |
|:---:|:---:|---|
| `FC=0.5` | `FC=0,5` | Se usa punto, no coma |
| `FC=-0.8` | `FC=-.8` | Hay que poner el 0 delante |
| `FC=1` o `FC=1.0` | `FC=7` | Tiene que estar entre -1 y 1 |

---

## 📤 Salida

El fichero de salida cuenta **paso a paso** cómo ha razonado el programa. Empieza por el objetivo y va hacia atrás, buscando qué reglas permiten llegar a él. Esto se llama **encadenamiento hacia atrás**.

Con la BC y la BH de arriba, el razonamiento es este:

```mermaid
flowchart LR
    A["golpeLen<br/>FC = 0.7"] --> R1{{"R1 (o)<br/>FC = 0.7"}}
    B["pasoEx<br/>FC = 0.5"] --> R1
    R1 -->|"0.49"| F["fatigado<br/>FC = 0.49"]
    F --> R2{{"R2<br/>FC = 0.9"}}
    C["buenaRecu<br/>FC = 0.6"] --> R3{{"R3<br/>FC = -0.6"}}
    R2 -->|"0.441"| D["🎯 debRes<br/>FC = 0.127"]
    R3 -->|"-0.36"| D
    classDef hecho fill:#238636,color:#ffffff,stroke:#238636
    classDef regla fill:#1f6feb,color:#ffffff,stroke:#1f6feb
    classDef medio fill:#8957e5,color:#ffffff,stroke:#8957e5
    classDef meta fill:#bf4b00,color:#ffffff,stroke:#bf4b00
    class A,B,C hecho
    class R1,R2,R3 regla
    class F medio
    class D meta
```

🟢 hechos que nos dan · 🔵 reglas · 🟣 hechos que deduce el programa · 🟠 objetivo

**Resultado:** `Objetivo debRes, FC=0.126562`. Hay algo de evidencia de que le falta resistencia, pero muy poca, porque se recupera bien entre asaltos.

### 🧮 Los tres casos

El programa combina los FC de tres maneras:

| Caso | Cuándo se usa | En el ejemplo |
|---|---|---|
| **Caso 1** | La regla tiene varios antecedentes. Con «y» se coge el **menor**, con «o» el **mayor** | max(0.7, 0.5) = **0.7** |
| **Caso 3** | Se combina el FC de los antecedentes con el FC de la regla: se **multiplican** (si el de los antecedentes es negativo, cuenta como 0) | 0.7 · 0.7 = **0.49** |
| **Caso 2** | Hay más de una regla con el mismo consecuente: se **juntan** en un solo FC | 0.441 y -0.36 dan **0.127** |

<details>
<summary>📐 <b>Ver las fórmulas</b></summary>

<br/>

```
Caso 1    FC(A^B) = min(FC(A), FC(B))
          FC(AvB) = max(FC(A), FC(B))

Caso 3    FC(C) = FC(R) · max(0, FC(antecedentes))

Caso 2    Ambos positivos:   FC = FC(C1) + FC(C2) · (1 - FC(C1))
          Ambos negativos:   FC = FC(C1) + FC(C2) · (1 + FC(C1))
          Signos distintos:  FC = (FC(C1) + FC(C2)) / (1 - min(|FC(C1)|, |FC(C2)|))
```

</details>

<details>
<summary>🔍 <b>Qué significa cada línea del fichero de salida</b></summary>

<br/>

| Línea | Significado |
|---|---|
| `Verificar( Meta, BH={ ... } ) -> FC=x` | Se busca la meta en la base de hechos y se devuelve su FC |
| `Verificar( Meta, BH={ ... } )` | Sin `-> FC=x`: no está, hay que deducirla a través de las reglas |
| `CC={ ... }` | Reglas que tienen como consecuente la meta (conjunto conflicto). Si está vacío, ninguna regla la deduce y se le asigna FC=0 |
| `R={ ... }` | Regla que se va a resolver |
| `Eliminar Rx -> CC={ ... }` | Se elimina de CC la regla seleccionada y se muestran las que quedan |
| `NuevasMetas={ ... }` | Antecedentes de la regla que hay que resolver |
| `Meta=...` | Antecedente seleccionado como meta |
| `Rx (regla activada)` | Se calcula el FC de esa regla |
| `Caso x: ..., FC=x` | Caso utilizado y su resultado |
| `BH={ ... }` | Base de hechos actualizada tras calcular la meta |
| `Objetivo ..., FC=x` | 🎯 El objetivo y su factor de certeza final |

Cada tabulación indica que se están realizando cálculos dentro de una nueva meta. Si aparece `FC=-0`, es equivalente a `FC=0`.

</details>

<details>
<summary>📄 <b>Ver el fichero de salida completo de este ejemplo</b></summary>

<br/>

```
Base de Conocimiento: BC-ejemplo.txt
Base de Hechos: BH-ejemplo.txt
Objetivo: debRes

Verificar( debRes, BH={ golpeLen,pasoEx,buenaRecu } )
CC={ R2,R3 }
R={ R3 }
Eliminar R3 -> CC={ R2 }
NuevasMetas={ buenaRecu }
	Meta=buenaRecu
	NuevasMetas={ }
	Verificar( buenaRecu, BH={ golpeLen,pasoEx,buenaRecu } ) -> FC=0.6
R3 (regla activada)
	Caso 3: debRes, FC=-0.36
R={ R2 }
Eliminar R2 -> CC={ }
NuevasMetas={ fatigado }
	Meta=fatigado
	NuevasMetas={ }
	Verificar( fatigado, BH={ golpeLen,pasoEx,buenaRecu } )
	CC={ R1 }
	R={ R1 }
	Eliminar R1 -> CC={ }
	NuevasMetas={ golpeLen,pasoEx }
		Meta=pasoEx
		NuevasMetas={ golpeLen }
		Verificar( pasoEx, BH={ golpeLen,pasoEx,buenaRecu } ) -> FC=0.5
		Meta=golpeLen
		NuevasMetas={ }
		Verificar( golpeLen, BH={ golpeLen,pasoEx,buenaRecu } ) -> FC=0.7
	R1 (regla activada)
		Caso 1: golpeLen o pasoEx, FC=0.7
		Caso 3: fatigado, FC=0.49
	BH={ golpeLen,pasoEx,buenaRecu,fatigado }
R2 (regla activada)
	Caso 3: debRes, FC=0.441
Caso 2: debRes, FC=0.126562
BH={ golpeLen,pasoEx,buenaRecu,fatigado,debRes }

Objetivo debRes, FC=0.126562
```

</details>

---

## ❌ Errores

| Si aparece... | Qué ha pasado | Cómo se arregla |
|---|---|---|
| `Formato y numero de argumentos incorrectos` | Falta la BC o la BH en el comando | Escribe las dos: primero la BC y después la BH |
| `No se ha podido leer BC <nombre>` | La BC no existe, su nombre está mal escrito o no está en la carpeta | Revisa el nombre y que esté junto a `SBR-FC.exe` |
| `No se ha podido leer BH <nombre>` | Lo mismo, pero con la BH | Revisa el nombre y que esté junto a `SBR-FC.exe` |
| `Formato incorrecto de la linea x de <fichero>` | Esa línea no sigue el formato | Ve a la línea `x` y compárala con el apartado [Formato](#-formato) |

---

## 🥊 Ejemplo completo: el boxeador

> *¿En qué área tiene el boxeador su mayor debilidad y, por tanto, en cuál debería centrar su entrenamiento?*

La carpeta [`Prueba-A-Boxeo`](Prueba-A-Boxeo) contiene un problema propio con **18 reglas** y **13 hechos**. Cada base de hechos pregunta por un área distinta:

| | Área | Fichero | Objetivo | FC |
|:---:|---|---|---|:---:|
| 🥇 | **Resistencia** | `BH-A.3.txt` | `debRes` | **0.4708** |
| 🥈 | Defensa | `BH-A.2.txt` | `debDef` | 0.4503 |
| 🥉 | Mentalidad | `BH-A.4.txt` | `debMen` | 0.4383 |
| 4 | Ataque | `BH-A.1.txt` | `debAtaq` | 0.4221 |

**Conclusión:** su mayor debilidad es la **resistencia**, aunque por poco. Además, la fatiga influye en las cuatro áreas, así que mejorar la resistencia ayudaría a reducir el resto de debilidades.

📖 El enunciado, las redes de inferencia y la explicación completa están en la [memoria](Memoria.pdf).

---

## 📁 Qué hay en este repositorio

| Archivo | Contenido |
|---|---|
| [`SBR-FC.cpp`](SBR-FC.cpp) | El código del programa |
| [`Prueba-A-Boxeo`](Prueba-A-Boxeo) | La BC, las cuatro BH y sus salidas |
| [`Memoria.pdf`](Memoria.pdf) | Cómo está hecho y análisis del ejemplo |

## 🚧 Limitaciones

- No detecta reglas que se llaman entre sí en círculo (A depende de B y B depende de A).
- Los ficheros tienen que estar en la misma carpeta desde la que se ejecuta el programa.

## 📚 Sobre el proyecto

Práctica individual de **Sistemas Inteligentes**, 3.º del Grado en Ingeniería Informática, **Universidad de Murcia**, curso 2026/2027.

El motor de inferencias adapta el encadenamiento hacia atrás de los apuntes de la asignatura (*P2.1. Fundamentos teóricos*, Universidad de Murcia, 2026) para incluir los factores de certeza. Los apuntes no están incluidos aquí.

<div align="center">

**Hecho por Victoria Gimeno Avilés**

</div>
