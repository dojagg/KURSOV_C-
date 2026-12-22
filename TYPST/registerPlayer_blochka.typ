// Блок-схема метода registerPlayer() — приложение В пояснительной записки.
// Рамка подключена НАПРЯМУЮ, как в diagram._copytyp.typ:
// файл frame_registerPlayer.pdf должен лежать рядом с этим .typ
// Компиляция: typst compile registerPlayer_blochka.typ
#set page(
  paper: "a4",
  flipped: false,
  margin: (left: 31mm, top: 16mm, right: 15mm, bottom: 15mm),
  background: image("frame_registerPlayer.pdf", width: 100%, height: 100%),
)
#set text(font: "Times New Roman", lang: "ru", size: 7pt)

// --- ПАРАМЕТРЫ СЕТКИ ---
// Компактная схема (11 строк), встаёт в свободное поле рамки:
// внутреннее поле x 20..204 мм, y 6.6..236 мм (штамп ниже 236 мм),
// полоса обозначения справа x>=188.7 мм при y<=106.7 мм.
#let dx = 62pt
#let dy = 56pt
#let cols = 7
#let letters = ("A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K")

// Центр ячейки по номеру столбца (1..7) и номеру строки (1..11)
#let cx(col) = (col - 0.5) * dx
#let cy(row) = (row - 0.5) * dy

// Правый контур возврата цикла — между столбцами 06 и 07 (не упирается в полосу обозначения)
#let rx = 360pt

// Общая шина выходов блоков throw (строка между J и K)
#let bus-y = cy(10) + 28pt

// --- ПРОПОРЦИИ ГОСТ (ровно 1.5:1) ---
#let bw = 54pt
#let bh = 36pt

// --- ГЕОМЕТРИЧЕСКИЕ ПРИМИТИВЫ ---

// Начало / Конец
#let node-start-end(x, y, label) = {
  place(top + left, dx: x - 24pt, dy: y - 10pt, rect(width: 48pt, height: 20pt, radius: 10pt, stroke: 0.8pt, fill: rgb("ffffff"), align(center + horizon, text(weight: "bold", size: 7.5pt, label))))
}

// Процесс
#let node-process(x, y, label) = {
  place(top + left, dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: 0.8pt, fill: rgb("ffffff"), inset: 1pt, align(center + horizon, label)))
}

// Вызов функции/процедуры (с двойными вертикальными полосами) — ГОСТ 19.701
#let node-function(x, y, label) = {
  place(top + left, dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: 0.8pt, fill: rgb("ffffff"), inset: 1pt, align(center + horizon, label)))
  place(top + left, dx: x - bw/2 + 5.4pt, dy: y - bh/2, line(start: (0pt, 0pt), end: (0pt, bh), stroke: 0.8pt))
  place(top + left, dx: x + bw/2 - 5.4pt, dy: y - bh/2, line(start: (0pt, 0pt), end: (0pt, bh), stroke: 0.8pt))
}

// Данные
#let node-io(x, y, label) = {
  let skew = 5.5pt
  place(top + left, dx: x - bw/2, dy: y - bh/2,
    polygon(fill: rgb("ffffff"), stroke: 0.8pt, (skew, 0pt), (bw, 0pt), (bw - skew, bh), (0pt, bh))
  )
  place(top + left, dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: none, fill: none, inset: 2pt, align(center + horizon, label)))
}

// Условие (Ромб)
#let node-decision(x, y, label) = {
  place(top + left, dx: x - bw/2, dy: y - bh/2,
    polygon(fill: rgb("ffffff"), stroke: 0.8pt, (bw/2, 0pt), (bw, bh/2), (bw/2, bh), (0pt, bh/2))
  )
  place(top + left, dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: none, fill: none, inset: 1pt, align(center + horizon, label)))
}

// Текст "Да/Нет" — размещается вплотную к вершине, из которой выходит ветка
#let text-label(x, y, label) = { place(top + left, dx: x, dy: y, text(size: 6.2pt, weight: "regular", label)) }

// Комментарий слева от блока (скобка справа, текст прижат вправо)
#let comment-bracket-left(x, y, w, h, label, target-x) = {
  place(top + left, dx: x - w/2, dy: y - h/2, rect(width: w, height: h, stroke: none, fill: none, align(right + horizon, label)))
  let bx = x + w/2
  place(top + left, dx: bx, dy: y - h/2, line(start: (0pt, 0pt), end: (-3.5pt, 0pt), stroke: 0.8pt))
  place(top + left, dx: bx, dy: y + h/2, line(start: (0pt, 0pt), end: (-3.5pt, 0pt), stroke: 0.8pt))
  place(top + left, dx: bx, dy: y - h/2, line(start: (0pt, 0pt), end: (0pt, h), stroke: 0.8pt))
  place(top + left, dx: bx, dy: y, line(start: (0pt, 0pt), end: (target-x - bx, 0pt), stroke: (dash: "dotted", thickness: 0.8pt)))
}

// Комментарий справа от блока (скобка слева, текст прижат влево)
#let comment-right(x, y, w, h, label, target-x) = {
  place(top + left, dx: x - w/2, dy: y - h/2, rect(width: w, height: h, stroke: none, fill: none, align(left + horizon, label)))
  place(top + left, dx: x - w/2, dy: y - h/2, line(start: (0pt, 0pt), end: (3.5pt, 0pt), stroke: 0.8pt))
  place(top + left, dx: x - w/2, dy: y + h/2, line(start: (0pt, 0pt), end: (3.5pt, 0pt), stroke: 0.8pt))
  place(top + left, dx: x - w/2, dy: y - h/2, line(start: (0pt, 0pt), end: (0pt, h), stroke: 0.8pt))
  place(top + left, dx: target-x, dy: y, line(start: (0pt, 0pt), end: ((x - w/2) - target-x, 0pt), stroke: (dash: "dotted", thickness: 0.8pt)))
}

// Линии и стрелки
#let arrow-v(x, y-start, y-end) = {
  place(top + left, dx: x, dy: y-start, line(start: (0pt, 0pt), end: (0pt, y-end - y-start), stroke: 0.8pt))
  place(top + left, dx: x - 2.5pt, dy: y-end - 3.5pt, polygon(fill: black, (0pt, 0pt), (5pt, 0pt), (2.5pt, 3.5pt)))
}

#let line-v(x, y-start, y-end) = { place(top + left, dx: x, dy: y-start, line(start: (0pt, 0pt), end: (0pt, y-end - y-start), stroke: 0.8pt)) }
#let line-h(y, x-start, x-end) = { place(top + left, dx: x-start, dy: y, line(start: (0pt, 0pt), end: (x-end - x-start, 0pt), stroke: 0.8pt)) }

// --- ПРОПОРЦИОНАЛЬНАЯ РАЗМЕТКА ГОСТ (зоны поля схемы) ---
#let draw-grid-markup(show-cells: false) = {
  let ruler-y = -16pt
  let ruler-x = -13pt

  if show-cells {
    for c in range(cols + 1) {
      place(top + left, dx: c * dx, dy: 0pt,
        line(start: (0pt, 0pt), end: (0pt, letters.len() * dy), stroke: 0.3pt + luma(215))
      )
    }
    for r in range(letters.len() + 1) {
      place(top + left, dx: 0pt, dy: r * dy,
        line(start: (0pt, 0pt), end: (cols * dx, 0pt), stroke: 0.3pt + luma(215))
      )
    }
  }

  // Верхняя линейка (цифры 01..07)
  place(top + left, dx: 0pt, dy: ruler-y,
    line(start: (0pt, 0pt), end: (cols * dx, 0pt), stroke: 1pt)
  )
  for c in range(cols + 1) {
    let tx = c * dx
    place(top + left, dx: tx, dy: ruler-y - 3.5pt,
      line(start: (0pt, 0pt), end: (0pt, 7pt), stroke: 0.7pt)
    )
    if c < cols {
      let num = "0" + str(c + 1)
      place(top + left, dx: tx, dy: ruler-y + 1.5pt,
        box(width: dx, height: 11pt, align(center + horizon,
          text(size: 8pt, style: "italic", weight: "bold", num)
        ))
      )
    }
  }

  // Левая линейка (буквы A..K)
  place(top + left, dx: ruler-x, dy: 0pt,
    line(start: (0pt, 0pt), end: (0pt, letters.len() * dy), stroke: 1pt)
  )
  for r in range(letters.len() + 1) {
    let ty = r * dy
    place(top + left, dx: ruler-x - 3.5pt, dy: ty,
      line(start: (0pt, 0pt), end: (7pt, 0pt), stroke: 0.7pt)
    )
    if r < letters.len() {
      place(top + left, dx: ruler-x + 1.5pt, dy: ty,
        box(width: 11pt, height: dy, align(center + horizon,
          text(size: 8pt, style: "italic", weight: "bold", letters.at(r))
        ))
      )
    }
  }
}


// --- ОТРИСОВКА БЛОК-СХЕМЫ registerPlayer (по коду ClubService.cpp) ---
// Стиль как у undoLastOperation: главный поток прямой колонкой (столбец 02),
// короткие боковые ветки, возврат цикла по правому контуру.
// Все стрелки ВХОДЯТ в блоки только сверху. Пересечений линий нет.
// Ошибки — 4 локальных блока throw (в коде 4 отдельных throw) в символе
// «вызов функции» (двойные вертикальные полосы); выхода из каждого throw
// собираются общей шиной внизу в единую стрелку в Конец.
#box(width: cols * dx, height: letters.len() * dy, stroke: none)[
  #draw-grid-markup(show-cells: false) // поставь true для проверки ячеек

  // ВСЁ СОДЕРЖИМОЕ СХЕМЫ сдвинуто на ОДНУ ЯЧЕЙКУ (62pt) вправо:
  // слева освобождено чистое поле для вертикали выхода throw #1 и общей шины
  // (раньше вертикаль x=8pt проходила насквозь через блок throw #2 в строке H)
  #place(top + left, dx: 62pt, box(width: cols * dx, height: letters.len() * dy, stroke: none)[

  // ==========================================
  // ГЛАВНЫЙ ПОТОК — СТОЛБЕЦ 02
  // ==========================================
  // Строка A
  #node-start-end(cx(2), cy(1), "Начало")
  #arrow-v(cx(2), cy(1) + 10pt, cy(2) - bh/2)

  // Строка B — входные данные
  #node-io(cx(2), cy(2), [
    #text(size: 5.2pt)[
      Вх.: list, club,\
      newPlayer,\
      insertAtFront
    ]
  ])
  #comment-bracket-left(cx(1), cy(2), 60pt, 34pt, [#text(size: 6pt)[list – очередь;\ club – клуб;\ newPlayer – игрок;\ insertAtFront –\ в начало?]], cx(2) - bw/2)
  #arrow-v(cx(2), cy(2) + bh/2, cy(3) - bh/2)

  // Строка C — проверка пустого указателя
  #node-decision(cx(2), cy(3), [
    #text(size: 5.4pt)[
      newPlayer ==\
      nullptr?
    ]
  ])
  #comment-right(cx(3), cy(3), 60pt, 34pt, [#text(size: 6pt)[Проверка\ пустого\ указателя]], cx(2) + bw/2)
  #text-label(cx(2) + 5pt, cy(3) + bh/2 + 3pt, "Нет")
  #arrow-v(cx(2), cy(3) + bh/2, cy(4) - bh/2)
  // «Да» -> влево к блоку throw (столбец 01, строка D)
  #text-label(cx(1) + 17pt, cy(3) - 12pt, "Да")
  #line-h(cy(3), cx(2) - bw/2, cx(1))
  #line-v(cx(1), cy(3), cy(4) - bh/2)

  // Строка D — throw при пустом указателе + инициализация
  #node-function(cx(1), cy(4), [
    #text(size: 5pt)[
      throw\
      InputException\
      (nullptr)\
      выход из метода
    ]
  ])
  #comment-bracket-left(-32pt, cy(4), 48pt, 30pt, [#text(size: 6pt)[Передан пустой\ указатель на игрока]], cx(1) - bw/2)
  #node-process(cx(2), cy(4), [
    #text(size: 5.2pt)[
      currentPayroll = 0;\
      it = list.begin()
    ]
  ])
  #comment-right(cx(3), cy(4), 60pt, 34pt, [#text(size: 6pt)[Инициализация\ суммы и\ итератора]], cx(2) + bw/2)
  #arrow-v(cx(2), cy(4) + bh/2, cy(5) - bh/2)
  // Выход из throw #1 рисуется ВНЕ сдвинутой сетки (см. низ файла)

  // Строка E — условие цикла обхода
  #node-decision(cx(2), cy(5), [
    #text(size: 5.6pt)[
      it !=\
      list.end()?
    ]
  ])
  #comment-bracket-left(cx(1), cy(5), 60pt, 34pt, [#text(size: 6pt)[Обход всех\ записей\ очереди]], cx(2) - bw/2)
  // «Нет» (обход закончен) -> короткая стрелка вниз к проверке бюджета
  #text-label(cx(2) + 5pt, cy(5) + bh/2 + 3pt, "Нет")
  #arrow-v(cx(2), cy(5) + bh/2, cy(6) - bh/2)
  // «Да» -> вправо в тело цикла (столбец 05)
  #text-label(cx(2) + bw/2 + 4pt, cy(5) - 12pt, "Да")
  #line-h(cy(5), cx(2) + bw/2, cx(5))
  #line-v(cx(5), cy(5), cy(6) - bh/2)

  // Строка F — проверка бюджета + проверка дубликата ID
  #node-decision(cx(2), cy(6), [
    #text(size: 5.2pt)[
      Превышен\
      бюджет?
    ]
  ])
  #comment-right(cx(3), cy(6), 60pt, 34pt, [#text(size: 6pt)[Контроль\ бюджета\ клуба]], cx(2) + bw/2)
  #text-label(cx(2) + 5pt, cy(6) + bh/2 + 3pt, "Нет")
  #arrow-v(cx(2), cy(6) + bh/2, cy(7) - bh/2)
  // «Да» -> влево к блоку throw (столбец 01, строка H)
  #text-label(cx(1) + 17pt, cy(6) - 12pt, "Да")
  #line-h(cy(6), cx(2) - bw/2, cx(1))
  #line-v(cx(1), cy(6), cy(8) - bh/2)

  #node-decision(cx(5), cy(6), [
    #text(size: 5.2pt)[
      ID совпал\
      с newPlayer?
    ]
  ])
  #text-label(cx(5) + 5pt, cy(6) + bh/2 + 3pt, "Нет")
  #arrow-v(cx(5), cy(6) + bh/2, cy(7) - bh/2)
  // «Да» (дубликат ID) -> влево к блоку throw (столбец 04, строка G)
  #text-label(cx(5) - bw/2 - 18pt, cy(6) - 12pt, "Да")
  #line-h(cy(6), cx(5) - bw/2, 195pt)
  #line-v(195pt, cy(6), cy(7) - bh/2)

  // Строка G — выбор позиции добавления + проверка типа + throw за дубликат ID
  #node-decision(cx(2), cy(7), [
    #text(size: 5.4pt)[
      В начало\
      очереди?
    ]
  ])
  // «Да» -> вниз к push_front (добавление в начало)
  #text-label(cx(2) + 5pt, cy(7) + bh/2 + 3pt, "Да")
  #arrow-v(cx(2), cy(7) + bh/2, cy(8) - bh/2)
  // «Нет» -> вправо к push_back (столбец 03)
  #text-label(cx(2) + bw/2 + 4pt, cy(7) - 12pt, "Нет")
  #line-h(cy(7), cx(2) + bw/2, cx(3))
  #arrow-v(cx(3), cy(7), cy(8) - bh/2)

  #node-function(195pt, cy(7), [
    #text(size: 5pt)[
      throw\
      InputException\
      (дубликат ID)\
      выход из метода
    ]
  ])

  #node-decision(cx(5), cy(7), [
    #text(size: 5.4pt)[
      Элемент –\
      игрок?
    ]
  ])
  // «Да» (игрок) -> вниз к проверке номера
  #text-label(cx(5) + 5pt, cy(7) + bh/2 + 3pt, "Да")
  #arrow-v(cx(5), cy(7) + bh/2, cy(8) - bh/2)
  // «Нет» (не игрок) -> обход проверки номера справа через столбец 06
  #text-label(cx(5) + bw/2 + 4pt, cy(7) - 12pt, "Нет")
  #line-h(cy(7), cx(5) + bw/2, cx(6))
  #line-v(cx(6), cy(7), (cy(8) + cy(9)) / 2)
  #line-h((cy(8) + cy(9)) / 2, cx(6), cx(5))

  // Строка H — добавление в очередь + проверка номера + throw за бюджет
  #node-function(cx(1), cy(8), [
    #text(size: 5pt)[
      throw\
      InputException\
      (бюджет)\
      выход из метода
    ]
  ])
  #comment-bracket-left(-29pt, cy(8), 42pt, 30pt, [#text(size: 6pt)[Превышен\ годовой бюджет\ клуба]], cx(1) - bw/2)
  #node-function(cx(2), cy(8), [
    #text(size: 5.2pt)[
      В начало очереди:\
      list.push\_front(\
      newPlayer)
    ]
  ])
  #node-function(cx(3), cy(8), [
    #text(size: 5.2pt)[
      В конец очереди:\
      list.push\_back(\
      newPlayer)
    ]
  ])
  #node-decision(cx(5), cy(8), [
    #text(size: 5.2pt)[
      Номер\
      занят?
    ]
  ])
  #text-label(cx(5) + 5pt, cy(8) + bh/2 + 3pt, "Нет")
  #arrow-v(cx(5), cy(8) + bh/2, cy(9) - bh/2)
  // «Да» (номер занят) -> влево и вниз к блоку throw (строка J)
  #text-label(cx(5) - bw/2 - 18pt, cy(8) - 12pt, "Да")
  #line-h(cy(8), cx(5) - bw/2, 230pt)
  #line-v(230pt, cy(8), cy(10) - bh/2)

  // Выход из throw #2 (бюджет) вниз к общей шине
  #line-v(cx(1), cy(8) + bh/2, bus-y)

  // Слияние веток добавления -> пересчёт численности (вход СВЕРХУ)
  #line-v(cx(2), cy(8) + bh/2, cy(8) + bh/2 + 6pt)
  #line-v(cx(3), cy(8) + bh/2, cy(8) + bh/2 + 6pt)
  #line-h(cy(8) + bh/2 + 6pt, cx(3), cx(2))
  #arrow-v(cx(2), cy(8) + bh/2 + 6pt, cy(9) - bh/2)

  // Строка I — пересчёт численности + накопление фонда зарплат
  #node-process(cx(2), cy(9), [
    #text(size: 5.2pt)[
      club.staff\_count =\
      list.getCount()
    ]
  ])
  #comment-right(cx(3), cy(9), 60pt, 34pt, [#text(size: 6pt)[Обновление\ численности\ состава]], cx(2) + bw/2)
  #arrow-v(cx(2), cy(9) + bh/2, cy(10) - bh/2)

  #node-process(cx(5), cy(9), [
    #text(size: 5.2pt)[
      Накопление фонда:\
      currentPayroll +=\
      person-\>getSalary()
    ]
  ])

  // Выход из throw #3 (дубликат ID) вниз к общей шине
  #line-v(195pt, cy(7) + bh/2, bus-y)

  // Строка J — запись события в журнал + throw за занятый номер
  #node-io(cx(2), cy(10), [
    #text(size: 5.2pt)[
      logAction: запись\
      в logs.txt\
      (фамилия, ID)
    ]
  ])
  #comment-right(cx(3), cy(10), 60pt, 34pt, [#text(size: 6pt)[Запись события\ в журнал]], cx(2) + bw/2)
  // Прямая стрелка вниз в Конец (шина throw вливается в неё)
  #arrow-v(cx(2), cy(10) + bh/2, cy(11) - 10pt)

  #node-function(230pt, cy(10), [
    #text(size: 5pt)[
      throw\
      InputException\
      (номер занят)\
      выход из метода
    ]
  ])
  // Выход из throw #4 (номер) вниз к общей шине
  #line-v(230pt, cy(10) + bh/2, bus-y)

  // Строка K
  #node-start-end(cx(2), cy(11), "Конец")

  // (общая шина выходов throw рисуется вне сдвинутой сетки — см. низ файла)

  // ==========================================
  // ВОЗВРАТ ЦИКЛА — из накопления фонда вправо и вверх
  // по правому краю к вертикали «инициализация -> условие цикла»
  // ==========================================
  #line-v(279pt, 504pt, 494pt )
  #line-h(504pt, 279pt, rx)
  #line-v(rx, 504pt, (cy(4) + cy(5)) / 2 + 4pt)
  #line-h((cy(4) + cy(5)) / 2 + 4pt, rx, cx(2))
  ]) // конец содержимого, сдвинутого на ячейку вправо

  // ==========================================
  // ВНЕ СДВИНУТОЙ СЕТКИ (координаты внешнего бокса):
  // выход throw #1 по левому полю + ОБЩАЯ ШИНА выходов throw -> Конец.
  // После сдвига throw #1 и throw #2 стоят в x=93pt (было 31pt),
  // низ throw #1: y=214pt; шина на y=560pt; правый конец шины x=292pt
  // (выход throw #4 после сдвига: было 230pt).
  // ==========================================
  #line-v(93pt, 214pt, 222pt)
  #line-h(222pt, 93pt, 8pt)
  #line-v(8pt, 222pt, 560pt)
  #line-h(560pt, 8pt, 292pt)

]
