<div align="center">

```
 ┌───────────────────────────────────────────────┐
 │                                               │
 │      ⟁   A L G O R I T M Y   &               │
 │          D A T O V É   S T R U K T U R Y      │
 │                                               │
 └───────────────────────────────────────────────┘
```

*„Paměť je jen prázdnota, dokud do ní nevložíš strukturu."*

<br>

![Jazyk](https://img.shields.io/badge/jazyk-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Standard](https://img.shields.io/badge/standard-C11-0d1117?style=for-the-badge)
![Stav](https://img.shields.io/badge/stav-ve%20výstavbě-6e40c9?style=for-the-badge)
![Závislosti](https://img.shields.io/badge/závislosti-žádné-2ea043?style=for-the-badge)

</div>

---

## ◈ O projektu

Tento repozitář je sbírkou fundamentálních datových struktur a algoritmů
implementovaných **od nuly v jazyce C** – bez knihoven třetích stran,
bez abstrakcí, které by zakrývaly podstatu.

Vznikl jako soubor úloh k univerzitnímu zápočtu, ale jeho skutečný cíl je hlubší:
porozumět tomu, **jak data žijí v paměti**, jak se rodí, jak se přesouvají
a jak zanikají.

> Každý `malloc` je slib. Každý `free` je jeho splnění.

---

## ◈ Mapa struktur

| Symbol | Struktura | Adresář | Princip | Stav |
|:---:|---|---|---|:---:|
| ⟳ | **Konečný stavový automat** | [`FSA/`](./FSA) | Klasifikace vstupu průchodem přes konečnou množinu stavů | ✦ |
| ▦ | **Vektor** (dynamické pole) | [`Vektor/`](./Vektor) | Souvislý blok paměti s geometrickým růstem kapacity | ✦ |
| ⛓ | **Spojový seznam** | `LinkedList/` | Uzly propojené ukazateli, paměť roztroušená v haldě | ◌ |
| ▲ | **Halda** (heap) | `Heap/` | Úplný binární strom uložený v poli, invariant haldy | ◌ |
| ⑂ | **Binární strom** | `BinaryTree/` | Rekurzivní hierarchie uzlů, uspořádání klíčů | ◌ |
| ⌗ | **Hashovací funkce** | `HashFunction/` | Zobrazení nekonečné množiny klíčů do konečného prostoru | ◌ |

<sub>✦ implementováno &nbsp;·&nbsp; ◌ připravuje se</sub>

---

## ◈ Asymptotická složitost

| Struktura | Přístup | Vyhledání | Vložení | Odebrání |
|---|:---:|:---:|:---:|:---:|
| Vektor | $\mathcal{O}(1)$ | $\mathcal{O}(n)$ | $\mathcal{O}(1)^{*}$ | $\mathcal{O}(n)$ |
| Spojový seznam | $\mathcal{O}(n)$ | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ | $\mathcal{O}(1)^{\dagger}$ |
| Halda | $\mathcal{O}(1)^{\ddagger}$ | $\mathcal{O}(n)$ | $\mathcal{O}(\log n)$ | $\mathcal{O}(\log n)$ |
| Binární vyhledávací strom | — | $\mathcal{O}(\log n)$ / $\mathcal{O}(n)$ | $\mathcal{O}(\log n)$ / $\mathcal{O}(n)$ | $\mathcal{O}(\log n)$ / $\mathcal{O}(n)$ |
| Hashovací tabulka | — | $\mathcal{O}(1)$ / $\mathcal{O}(n)$ | $\mathcal{O}(1)$ / $\mathcal{O}(n)$ | $\mathcal{O}(1)$ / $\mathcal{O}(n)$ |
| FSA | — | $\mathcal{O}(n)$ v délce vstupu | — | — |

<sub>
* amortizovaně &nbsp;·&nbsp;
† při známém ukazateli na uzel &nbsp;·&nbsp;
‡ pouze minimum / maximum &nbsp;·&nbsp;
zápis A / B =
