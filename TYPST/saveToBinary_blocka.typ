// Настройки страницы под формат А4 (книжный)
#set page(
  paper: "a4",
  flipped: false,
  margin: (x: 1.0cm, y: 1.2cm),
)
#set text(font: "Times New Roman", lang: "ru", size: 7pt)

// --- ПАРАМЕТРЫ СЕТКИ (6 столбцов x 9 строк) ---
#let dx = 72pt
#let dy = 58pt
#let cols = 6
#let letters = ("A", "B", "C", "D", "E", "F", "G", "H", "J")

// Центр ячейки по номеру столбца (1..6) и номеру строки (1..9)
#let cx(col) = (col - 0.5) * dx
#let cy(row) = (row - 0.5) * dy

// --- ПРОПОРЦИИ ГОСТ (1.47 ≈ 1.5:1), С ЗАЗОРОМ ДЛЯ СТРЕЛОК ---
#let bw = 56pt
#let bh = 38pt

// --- ГЕОМЕТРИЧЕСКИЕ ПРИМИТИВЫ ---

// Начало / Конец
#let node-start-end(x, y, label) = {
  place(top + left, dx: x - bw/2, dy: y - 10pt, rect(width: bw, height: 20pt, radius: 10pt, stroke: 0.8pt, fill: rgb("ffffff"), align(center + horizon, text(weight: "bold", size: 7.5pt, label))))
}

// Процесс
#let node-process(x, y, label) = {
  place(top + left, dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: 0.8pt, fill: rgb("ffffff"), inset: 1pt, align(center + horizon, label)))
}

// Функция (с двойными краями, 10% от ширины = 5.6pt)
#let node-function(x, y, label) = {
  place(top + left, dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: 0.8pt, fill: rgb("ffffff"), inset: 1pt, align(center + horizon, label)))
  place(top + left, dx: x - bw/2 + 5.6pt, dy: y - bh/2, line(start: (0pt, 0pt), end: (0pt, bh), stroke: 0.8pt))
  place(top + left, dx: x + bw/2 - 5.6pt, dy: y - bh/2, line(start: (0pt, 0pt), end: (0pt, bh), stroke: 0.8pt))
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
#let text-label(x, y, label) = { place(top + left, dx: x, dy: y, text(size: 6.5pt, weight: "regular", label)) }

// Комментарии
#let comment-bracket-left(x, y, w, h, label, target-x) = {
  place(top + left, dx: x - w/2, dy: y - h/2, rect(width: w, height: h, stroke: none, fill: none, align(right + horizon, label)))
  let bx = x + w/2
  place(top + left, dx: bx, dy: y - h/2, line(start: (0pt, 0pt), end: (-3.5pt, 0pt), stroke: 0.8pt))
  place(top + left, dx: bx, dy: y + h/2, line(start: (0pt, 0pt), end: (-3.5pt, 0pt), stroke: 0.8pt))
  place(top + left, dx: bx, dy: y - h/2, line(start: (0pt, 0pt), end: (0pt, h), stroke: 0.8pt))
  place(top + left, dx: bx, dy: y, line(start: (0pt, 0pt), end: (target-x - bx, 0pt), stroke: (dash: "dotted", thickness: 0.8pt)))
}

// Линии и стрелки
#let arrow-v(x, y-start, y-end) = {
  place(top + left, dx: x, dy: y-start, line(start: (0pt, 0pt), end: (0pt, y-end - y-start), stroke: 0.8pt))
  place(top + left, dx: x - 2.5pt, dy: y-end - 3.5pt, polygon(fill: black, (0pt, 0pt), (5pt, 0pt), (2.5pt, 3.5pt)))
}

#let arrow-h(y, x-start, x-end) = {
  place(top + left, dx: x-start, dy: y, line(start: (0pt, 0pt), end: (x-end - x-start, 0pt), stroke: 0.8pt))
  if x-start < x-end { place(top + left, dx: x-end - 3.5pt, dy: y - 2.5pt, polygon(fill: black, (0pt, 0pt), (0pt, 5pt), (3.5pt, 2.5pt))) }
  else { place(top + left, dx: x-end, dy: y - 2.5pt, polygon(fill: black, (3.5pt, 0pt), (3.5pt, 5pt), (0pt, 2.5pt))) }
}

#let line-v(x, y-start, y-end) = { place(top + left, dx: x, dy: y-start, line(start: (0pt, 0pt), end: (0pt, y-end - y-start), stroke: 0.8pt)) }
#let line-h(y, x-start, x-end) = { place(top + left, dx: x-start, dy: y, line(start: (0pt, 0pt), end: (x-end - x-start, 0pt), stroke: 0.8pt)) }

// --- ПРОПОРЦИОНАЛЬНАЯ РАЗМЕТКА ГОСТ ---
#let draw-grid-markup(show-cells: false) = {
  let ruler-y = -17pt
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
    #draw-grid-markup(show-cells: false)

    // ==========================================
    // СТОЛБЕЦ 02 (Инициализация и выход), cx(2) = 108pt
    // Комментарии в СТОЛБЦЕ 01
    // ==========================================
    #node-start-end(cx(2), cy(1), "Начало")
    #arrow-v(cx(2), cy(1) + 10pt, cy(2) - bh/2)

    #node-io(cx(2), cy(2), [
      #text(6pt)[Вх.: const\
      Queue\<Person\*\>\&\
      list]
    ])
    #comment-bracket-left(40pt, cy(2), 44pt, 36pt, [#text(size: 6.2pt)[list – \ очередь\ персонала\ клуба]], cx(2) - bw/2)
    #arrow-v(cx(2), cy(2) + bh/2, cy(3) - bh/2)

    #node-function(cx(2), cy(3), [
      fStaff.open();\
      fPlayers.open()
    ])
    #comment-bracket-left(40pt, cy(3), 44pt, 36pt, [#text(size: 6.2pt)[Открытие\ бинарных\ файлов]], cx(2) - bw/2)
    #arrow-v(cx(2), cy(3) + bh/2, cy(4) - bh/2)

    #node-decision(cx(2), cy(4), [
      #text(size: 6.2pt)[
        Файлы\
        не открылись?
      ]
    ])
    #text-label(cx(2) + 5pt, cy(4) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(2), cy(4) + bh/2, cy(5) - bh/2)

    #node-function(cx(2), cy(5), [
      cur =\
      list.getBegin()
    ])
    #comment-bracket-left(40pt, cy(5), 44pt, 36pt, [#text(size: 6.2pt)[Иниц. указателя\ на начало\ очереди]], cx(2) - bw/2)
    #arrow-v(cx(2), cy(5) + bh/2, cy(6) - bh/2)

    // Цикл обхода очереди (F02)
    #node-decision(cx(2), cy(6), [
      cur !=\
      nullptr?
    ])

    // Вход в тело цикла (Да -> влево по X=6, вверх на Y=-1pt в Столбец 05)
    #text-label(50pt, cy(6) - 9pt, "Да")
    #line-h(cy(6), 6pt, cx(2) - bw/2)
    #line-v(6pt, -1pt, cy(6))
    #line-h(-1pt, 6pt, cx(5))
    #arrow-v(cx(5), -1pt, cy(1) - bh/2)

    // Выход из цикла (Нет -> вниз к закрытию файлов G02)
    #text-label(cx(2) + 5pt, cy(6) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(2), cy(6) + bh/2, cy(7) - bh/2)

    #node-function(cx(2), cy(7), [
      fStaff.close();\
      fPlayers.close()
    ])
    #comment-bracket-left(40pt, cy(7), 44pt, 36pt, [#text(size: 6.2pt)[Закрытие\ бинарных\ файлов]], cx(2) - bw/2)

    // Выход к Конец (в Столбец 03 на уровень Y = cy(8))
    #line-v(cx(2), cy(7) + bh/2, cy(8))
    #arrow-h(cy(8), cx(2), cx(3) - bw/2)


    // ==========================================
    // СТОЛБЕЦ 03 (Ошибка и ЕДИНЫЙ КОНЕЦ), cx(3) = 180pt
    // ==========================================
    #text-label(cx(2) + bw/2 + 6pt, cy(4) - 9pt, "Да")
    #line-h(cy(4), cx(2) + bw/2, cx(3))
    #arrow-v(cx(3), cy(4), cy(6) - bh/2)

    #node-io(cx(3), cy(6), [
      "Ошибка\
      открытия\
      файлов"
    ])

    #line-v(cx(3), cy(6) + bh/2, cy(8) - 10pt)
    #arrow-v(cx(3), cy(8) - 10pt, cy(8) - 10pt)

    #node-start-end(cx(3), cy(8), "Конец")


    // ==========================================
    // СТОЛБЕЦ 05 (Тело цикла: выбор типа), cx(5) = 324pt
    // Комментарии в СТОЛБЦЕ 04, cx(4) = 252pt
    // ==========================================
    #node-decision(cx(5), cy(1), [
      #text(size: 5.6pt)[
        Элемент —\
        сотрудник\
        штаба?
      ]
    ])
    #comment-bracket-left(cx(4), cy(1), 52pt, 36pt, [#text(size: 6.2pt)[Проверка\ типа Staff]], cx(5) - bw/2)
    #text-label(cx(5) + 5pt, cy(1) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(5), cy(1) + bh/2, cy(2) - bh/2)

    #node-decision(cx(5), cy(2), [
      #text(size: 5.8pt)[
        Элемент —\
        футболист?
      ]
    ])
    #comment-bracket-left(cx(4), cy(2), 52pt, 36pt, [#text(size: 6.2pt)[Проверка\ типа Player]], cx(5) - bw/2)

    #text-label(cx(5) + 5pt, cy(2) + bh/2 + 3pt, "Да")
    #arrow-v(cx(5), cy(2) + bh/2, cy(3) - bh/2)

    #node-process(cx(5), cy(3), [
      Заполнение общих 
      полей PlayerRecord\
      rec (поля pl)
    ])
    #comment-bracket-left(cx(4), cy(3), 52pt, 36pt, [#text(size: 5.8pt)[Запись ID, ФИО,\ номера, оклада]], cx(5) - bw/2)

    // Стрелка от PlayerRecord к FieldPlayer
    #arrow-v(cx(5), cy(3) + bh/2, cy(4) - bh/2)

    // БЛОК 1: FieldPlayer (D05)
    #node-decision(cx(5), cy(4), [
      #text(size: 5.8pt)[
        Это полевой\
        игрок?
      ]
    ])
    #comment-bracket-left(cx(4), cy(4), 52pt, 36pt, [#text(size: 6.2pt)[Проверка\ полевого\ игрока]], cx(5) - bw/2)
    #text-label(cx(5) + 5pt, cy(4) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(5), cy(4) + bh/2, cy(5) - bh/2)

    // БЛОК 2: Goalkeeper (E05)
    #node-decision(cx(5), cy(5), [
      #text(size: 6.8pt)[
        Это\
        вратарь?
      ]
    ])
    #comment-bracket-left(cx(4), cy(5), 52pt, 36pt, [#text(size: 6.2pt)[Проверка\ вратаря]], cx(5) - bw/2)
    #text-label(cx(5) + 5pt, cy(5) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(5), cy(5) + bh/2, cy(7) - bh/2)

    #node-io(cx(5), cy(7), [
      #text(size: 5.5pt)[
        fPlayers.write(\&rec,\
        sizeof(PlayerRecord))
      ]
    ])
    #comment-bracket-left(cx(4), cy(7), 52pt, 36pt, [#text(size: 5.8pt)[Запись игрока в\ бинарный файл]], cx(5) - bw/2)
    #arrow-v(cx(5), cy(7) + bh/2, cy(9) - bh/2)

    #node-process(cx(5), cy(9), [
      cur = cur->next
    ])
    #comment-bracket-left(cx(4), cy(9), 52pt, 36pt, [#text(size: 5.8pt)[Переход к\ следующему\ узлу очереди]], cx(5) - bw/2)

    // Возврат цикла обхода по X = 15pt в зазор над cur != nullptr?
    #line-v(cx(5), cy(9) + bh/2, 9 * dy - 2pt)
    #line-h(9 * dy - 2pt, cx(5), 15pt)
    #line-v(15pt, 9 * dy - 2pt, 5 * dy + 4pt)
    #arrow-h(5 * dy + 4pt, 15pt, cx(2))


    // ==========================================
    // СТОЛБЕЦ 06 (Запись Staff, Field, GK), cx(6) = 396pt
    // ==========================================

    // Ветвь Staff -> Да
    #text-label(cx(5) + bw/2 + 6pt, cy(1) - 9pt, "Да")
    #line-h(cy(1), cx(5) + bw/2, cx(6))
    #arrow-v(cx(6), cy(1), cy(2) - bh/2)

    #node-process(cx(6), cy(2), [
      Заполнение полей\
      StaffRecord rec
    ])
    #arrow-v(cx(6), cy(2) + bh/2, cy(3) - bh/2)

    #node-io(cx(6), cy(3), [
        Запись данных\
        сотрудника в\
        staff.bin
    ])
    
    // Спуск из staff.bin по внешней правой шине X = 434pt на слияние перед cur = cur->next
    #line-v(cx(6), cy(3) + bh/2, cy(3) + bh/2 + 6pt)
    #line-h(cy(3) + bh/2 + 6pt, cx(6), 434pt)
    #line-v(434pt, cy(3) + bh/2 + 6pt, 8 * dy)
    #arrow-h(8 * dy, 434pt, cx(5))

    // БЛОК 3: Ветвь FieldPlayer -> Да (D06)
    #text-label(cx(5) + bw/2 + 4pt, cy(4) - 9pt, "Да")
    #arrow-h(cy(4), cx(5) + bw/2, cx(6) - bw/2)
    #node-process(cx(6), cy(4), [
        Заполнение\
        полей полевого\
        игрока
    ])
    #line-h(cy(4), cx(6) + bw/2, 428pt)

    // БЛОК 4: Ветвь Goalkeeper -> Да (E06)
    #text-label(cx(5) + bw/2 + 4pt, cy(5) - 9pt, "Да")
    #arrow-h(cy(5), cx(5) + bw/2, cx(6) - bw/2)
    #node-process(cx(6), cy(5), [
       Заполнение\
       полей\
       вратаря
    ])
    #line-h(cy(5), cx(6) + bw/2, 428pt)

    // Слияние FieldPlayer и Goalkeeper по шине X = 428pt в fPlayers.write() (строка F: cy(6))
    #line-v(428pt, cy(4), cy(6))
    #arrow-h(cy(6), 428pt, cx(5))

  ]
]