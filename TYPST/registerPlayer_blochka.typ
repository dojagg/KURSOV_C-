// Настройки страницы под формат А4 (книжный)
#set page(
  paper: "a4",
  flipped: false,
  margin: (x: 1.0cm, y: 1.2cm),
)
#set text(font: "Times New Roman", lang: "ru", size: 7pt)

// --- ПАРАМЕТРЫ СЕТКИ: СВОБОДНЫЕ ЗАЗОРЫ МЕЖДУ БЛОКАМИ ---
#let dx = 68pt
#let dy = 52pt
#let cols = 6
#let letters = ("A", "B", "C", "D", "E", "F", "G", "H", "J")

// Центр ячейки по номеру столбца (1..6) и номеру строки (1..9)
#let cx(col) = (col - 0.5) * dx
#let cy(row) = (row - 0.5) * dy

// --- СТРОГИЕ ПРОПОРЦИИ ГОСТ (ровно 1.5:1), зазоры: 14pt по X, 16pt по Y ---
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

// Функция (с двойными краями, 10% от ширины = 5.4pt)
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

// Текст "Да/Нет"
#let text-label(x, y, label) = { place(top + left, dx: x, dy: y, text(size: 6.2pt, weight: "regular", label)) }

// Комментарии
#let comment-bracket-left(x, y, w, h, label, target-x) = {
  place(top + left, dx: x - w/2, dy: y - h/2, rect(width: w, height: h, stroke: none, fill: none, align(right + horizon, label)))
  let bx = x + w/2
  place(top + left, dx: bx, dy: y - h/2, line(start: (0pt, 0pt), end: (-3.5pt, 0pt), stroke: 0.8pt))
  place(top + left, dx: bx, dy: y + h/2, line(start: (0pt, 0pt), end: (-3.5pt, 0pt), stroke: 0.8pt))
  place(top + left, dx: bx, dy: y - h/2, line(start: (0pt, 0pt), end: (0pt, h), stroke: 0.8pt))
  place(top + left, dx: bx, dy: y, line(start: (0pt, 0pt), end: (target-x - bx, 0pt), stroke: (dash: "dotted", thickness: 0.8pt)))
}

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

#let arrow-h(y, x-start, x-end) = {
  place(top + left, dx: x-start, dy: y, line(start: (0pt, 0pt), end: (x-end - x-start, 0pt), stroke: 0.8pt))
  if x-start < x-end { place(top + left, dx: x-end - 3.5pt, dy: y - 2.5pt, polygon(fill: black, (0pt, 0pt), (0pt, 5pt), (3.5pt, 2.5pt))) }
  else { place(top + left, dx: x-end - 3.5pt, dy: y - 2.5pt, polygon(fill: black, (3.5pt, 0pt), (3.5pt, 5pt), (0pt, 2.5pt))) }
}

#let line-v(x, y-start, y-end) = { place(top + left, dx: x, dy: y-start, line(start: (0pt, 0pt), end: (0pt, y-end - y-start), stroke: 0.8pt)) }
#let line-h(y, x-start, x-end) = { place(top + left, dx: x-start, dy: y, line(start: (0pt, 0pt), end: (x-end - x-start, 0pt), stroke: 0.8pt)) }

// --- ПРОПОРЦИОНАЛЬНАЯ РАЗМЕТКА ГОСТ ---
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

  // Верхняя линейка (цифры 01..06)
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

  // Левая линейка (буквы A..J)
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


// --- ОТРИСОВКА БЛОК-СХЕМЫ ---
#pad(left: 14pt)[
  #box(width: cols * dx, height: letters.len() * dy, stroke: none)[
    #draw-grid-markup(show-cells: false) // поставь true для проверки ячеек

    // ==========================================
    // СТОЛБЕЦ 02 (Проверки, цикл, сохранение), cx(2) = 102pt
    // Комментарии в СТОЛБЦЕ 01
    // ==========================================
    #node-start-end(cx(2), cy(1), "Начало")
    #arrow-v(cx(2), cy(1) + 10pt, cy(2) - bh/2)

    #node-io(cx(2), cy(2), [
      #text(size: 5.5pt)[
        Вх.: list, club,\
        Player\* newPlayer
      ]
    ])
    #comment-bracket-left(36pt, cy(2), 42pt, 34pt, [#text(size: 6pt)[list – очередь;\ newPlayer –\ новый игрок]], cx(2) - bw/2)
    #arrow-v(cx(2), cy(2) + bh/2, cy(3) - bh/2)

    #node-decision(cx(2), cy(3), [
      #text(size: 5.8pt)[
        Указатель\
        на игрока\
        пустой?
      ]
    ])
    #text-label(cx(2) + 5pt, cy(3) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(2), cy(3) + bh/2, cy(4) - bh/2)

    #node-decision(cx(2), cy(4), [
      #text(size: 5.4pt)[
        Возраст, \ 
        номер или оклад
        не- \ корректны?
      ]
    ])
    #comment-bracket-left(36pt, cy(4), 42pt, 34pt, [#text(size: 6pt)[Проверка\ границ полей\ и оклада]], cx(2) - bw/2)
    #text-label(cx(2) + 5pt, cy(4) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(2), cy(4) + bh/2, cy(5) - bh/2)

    #node-process(cx(2), cy(5), [
      #text(size: 5.5pt)[
        currentPayroll = 0;\
        cur = list.getBegin()
      ]
    ])
    #comment-bracket-left(36pt, cy(5), 42pt, 34pt, [#text(size: 6pt)[Иниц. суммы\ зарплат и\ указателя]], cx(2) - bw/2)
    #arrow-v(cx(2), cy(5) + bh/2, cy(6) - bh/2)

    // Цикл while (F02)
    #node-decision(cx(2), cy(6), [
      cur !=\
      nullptr?
    ])

    // Вход в тело цикла (Да -> влево по X=4, вверх на Y=-1pt в Столбец 05)
    #text-label(48pt, cy(6) - 9pt, "Да")
    #line-h(cy(6), 4pt, cx(2) - bw/2)
    #line-v(4pt, -1pt, cy(6))
    #line-h(-1pt, 4pt, cx(5))
    #arrow-v(cx(5), -1pt, cy(2) - bh/2)

    // Выход из цикла (Нет -> вниз к проверке бюджета)
    #text-label(cx(2) + 5pt, cy(6) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(2), cy(6) + bh/2, cy(7) - bh/2)

    #node-decision(cx(2), cy(7), [
      #text(size: 5.6pt)[
        Превышен\
        бюджет\
        клуба?
      ]
    ])
    #comment-bracket-left(36pt, cy(7), 42pt, 34pt, [#text(size: 6pt)[Контроль\ бюджета\ клуба]], cx(2) - bw/2)
    #text-label(cx(2) + 5pt, cy(7) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(2), cy(7) + bh/2, cy(8) - bh/2)

    #node-function(cx(2), cy(8), [
      #text(size: 5.4pt)[
        list.push\_back(\
        newPlayer);\
        club.staff\_count++
      ]
    ])
    #comment-bracket-left(36pt, cy(8), 42pt, 34pt, [#text(size: 6pt)[Добавление\ в очередь и\ штат]], cx(2) - bw/2)
    #arrow-v(cx(2), cy(8) + bh/2, cy(9) - bh/2)

    #node-io(cx(2), cy(9), [
      #text(size: 5.4pt)[
        Запись события\
        в logs.txt\
        (фамилия, ID)
      ]
    ])
    #comment-bracket-left(36pt, cy(9), 42pt, 34pt, [#text(size: 6pt)[Запись в\ системный\ журнал]], cx(2) - bw/2)

    // Штатный выход к Конец (из J02 в J03)
    #arrow-h(cy(9), 100pt + bw/2, cx(3) - 24pt)


    // ==========================================
    // СТОЛБЕЦ 03 (Шина ошибок и ЕДИНЫЙ КОНЕЦ), cx(3) = 170pt
    // ==========================================
    
    // Ветви ошибок из Колонки 02 (Да -> в шину ошибок cx(3))
    #text-label(cx(2) + bw/2 + 6pt, cy(3) - 9pt, "Да")
    #arrow-h(cy(3), cx(2) + bw/2, cx(3))

    #text-label(cx(2) + bw/2 + 6pt, cy(4) - 9pt, "Да")
    #arrow-h(cy(4), cx(2) + bw/2, cx(3))

    #text-label(cx(2) + bw/2 + 6pt, cy(7) - 9pt, "Да")
    #arrow-h(cy(7), cx(2) + bw/2, cx(3))

    // Общая вертикальная шина ошибок: от cy(2) до блока throw в H03
    #line-v(cx(3), cy(2), cy(8) - bh/2)
    #arrow-v(cx(3), cy(8) - bh/2 - 6pt, cy(8) - bh/2)

    #node-io(cx(3), cy(8), [
      Генерация\
      исключения\
      (throw)
    ])
    
    #arrow-v(cx(3), cy(8) + bh/2, cy(9) - 10pt)

    #node-start-end(cx(3), cy(9), "Конец")


    // ==========================================
    // СТОЛБЕЦ 05 (Тело цикла while), cx(5) = 306pt
    // ==========================================
    
    // БЛОК 1: Проверка ID (B05)
    #node-decision(cx(5), cy(2), [
      #text(size: 5.5pt)[
        ID уже\
        существует\
        в базе?
      ]
    ])
    #comment-right(cx(6), cy(2), 48pt, 34pt, [#text(size: 6pt)[Проверка\ дубликата\ ID]], cx(5) + bw/2)
    // Ошибка: ID совпал (Да -> влево к шине ошибок cx(3))
    #text-label(cx(4) + 30pt, cy(2) - 9pt, "Да")
    #arrow-h(cy(2), cx(5) - bw/2, 173pt)
    #text-label(cx(5) + 5pt, cy(2) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(5), cy(2) + bh/2, cy(3) - bh/2)

    // БЛОК 2: Проверка типа Player (C05)
    #node-decision(cx(5), cy(3), [
      #text(size: 5.8pt)[
        Элемент —\
        игрок?
      ]
    ])
    #comment-bracket-left(cx(4), cy(3), 48pt, 34pt, [#text(size: 6pt)[Проверка\ типа Player]], cx(5) - bw/2)
    
    // Если не игрок (Нет -> свободный обход справа по X = 342pt к слиянию перед подсчетом)
    #text-label(cx(5) + bw/2 + 4pt, cy(3) - 9pt, "Нет")
    #line-h(cy(3), cx(5) + bw/2, 390pt)
    #line-v(390pt, cy(3), cy(5) - bh/2 - 8pt)
    #arrow-h(cy(5) - bh/2 - 8pt, 390pt, 310pt)

    #text-label(cx(5) + 5pt, cy(3) + bh/2 + 3pt, "Да")
    #arrow-v(cx(5), cy(3) + bh/2, cy(4) - bh/2)

    // БЛОК 3: Проверка занятости номера (D05)
    #node-decision(cx(5), cy(4), [
      #text(size: 5.5pt)[
        Номер игрока\
        уже занят?
      ]
    ])
    #comment-right(cx(6), cy(4), 48pt, 34pt, [#text(size: 6pt)[Проверка\ занятости\ номера]], cx(5) + bw/2)
    // Ошибка: номер занят (Да -> влево к шине ошибок cx(3))
    #text-label(cx(4) + 30pt, cy(4) - 9pt, "Да")
    #arrow-h(cy(4), cx(5) - bw/2, 174pt)
    #text-label(cx(5) - 15pt, cy(4) + bh/2 + 1pt, "Нет")
    #arrow-v(cx(5), cy(4) + bh/2, cy(5) - bh/2)

    // БЛОК 4: Подсчет зарплат (E05)
    #node-process(cx(5), cy(5), [
      #text(size: 5.4pt)[
        currentPayroll +=\
        cur->data->\
        getSalary()
      ]
    ])
    #comment-bracket-left(cx(4), cy(5), 48pt, 34pt, [#text(size: 6pt)[Подсчет\ суммы\ зарплат]], cx(5) - bw/2)
    #arrow-v(cx(5), cy(5) + bh/2, cy(6) - bh/2)

    // БЛОК 5: Переход к следующему узлу (F05)
    #node-process(cx(5), cy(6), [
      cur = cur->next
    ])
    #comment-bracket-left(cx(4), cy(6), 48pt, 34pt, [#text(size: 6pt)[Переход к\ следующему\ узлу]], cx(5) - bw/2)

    // Возврат цикла обхода по X = 10pt в свободный зазор над ромбом cur != nullptr? (между E02 и F02)
    #line-v(cx(5), cy(6) + bh/2, cy(6) + bh/2 + 8pt)
    #line-h(cy(6) + bh/2 + 8pt, cx(5), 210pt)
    #line-v(210pt, cy(6) + bh/2 + 8pt, 5 * dy + 1pt)
    #arrow-h(5 * dy + 1pt, 210pt, 105pt)

  ]
]