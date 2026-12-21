// Блок-схема метода undoLastOperation() — приложение Б пояснительной записки.
// Рамка подключена НАПРЯМУЮ, как в diagram._copytyp.typ:
// файл frame_undoLastOperation.pdf должен лежать рядом с этим .typ
#set page(
  paper: "a4",
  flipped: false,
  margin: (left: 37mm, top: 18mm, right: 15mm, bottom: 15mm),
  background: image("frame_undoLastOperation.pdf", width: 100%, height: 100%),
)
#set text(font: "Times New Roman", lang: "ru", size: 7pt)

// --- ПАРАМЕТРЫ СЕТКИ: уплотнённая сетка, схема встаёт в свободное поле рамки
// (внутреннее поле рамки: x 20..204 мм, y 6.6..236 мм; штамп ниже y=236 мм) ---
#let dx = 64pt
#let dy = 44pt
#let cols = 6
#let letters = ("A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N")

// Центр ячейки по номеру столбца (1..6) и номеру строки (1..14)
#let cx(col) = (col - 0.5) * dx
#let cy(row) = (row - 0.5) * dy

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

  // Левая линейка (буквы A..N)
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


// --- ОТРИСОВКА БЛОК-СХЕМЫ undoLastOperation ---
// Правило: все стрелки входят в блоки ТОЛЬКО СВЕРХУ (в верхнюю грань).
#box(width: cols * dx, height: letters.len() * dy, stroke: none)[
    #draw-grid-markup(show-cells: false) // поставь true для проверки ячеек

    // ==========================================
    // СТОЛБЕЦ 03 (главный поток), cx(3) = 160pt
    // ==========================================
    #node-start-end(cx(3), cy(1), "Начало")
    #arrow-v(cx(3), cy(1) + 10pt, cy(2) - bh/2)

    #node-io(cx(3), cy(2), [
      #text(size: 5.5pt)[
        Вх.: list, club,\
        undoStack
      ]
    ])
    #comment-bracket-left(cx(2), cy(2), 60pt, 34pt, [#text(size: 6pt)[list – очередь;\ club – клуб;\ undoStack –\ стек отмены]], cx(3) - bw/2)
    #arrow-v(cx(3), cy(2) + bh/2, cy(3) - bh/2)

    #node-decision(cx(3), cy(3), [
      #text(size: 5.8pt)[
        Стек отмены\
        пуст?
      ]
    ])
    #text-label(cx(3) + 4pt, cy(3) + bh/2 + 1pt, "Нет")
    #arrow-v(cx(3), cy(3) + bh/2, cy(4) - bh/2)

    #node-process(cx(3), cy(4), [
      #text(size: 5.4pt)[
        action =\
        undoStack.top();\
        undoStack.pop()
      ]
    ])
    #comment-right(cx(4), cy(4), 60pt, 34pt, [#text(size: 6pt)[Извлечение\ действия\ из стека]], cx(3) + bw/2)
    #arrow-v(cx(3), cy(4) + bh/2, cy(5) - bh/2)

    #node-decision(cx(3), cy(5), [
      #text(size: 5.6pt)[
        type ==\
        UNDO\_ADD?
      ]
    ])
    #comment-bracket-left(cx(2), cy(5), 60pt, 34pt, [#text(size: 6pt)[Ветвление по типу:\ отмена\ добавления]], cx(3) - bw/2)
    #text-label(cx(3) + 5pt, cy(5) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(3), cy(5) + bh/2, cy(6) - bh/2)

    #node-decision(cx(3), cy(6), [
      #text(size: 5.4pt)[
        type ==\
        UNDO\_DELETE?
      ]
    ])
    #comment-right(cx(4), cy(6), 60pt, 34pt, [#text(size: 6pt)[Отмена\ удаления\ записи]], cx(3) + bw/2)
    #text-label(cx(3) + 5pt, cy(6) + bh/2 + 3pt, "Нет")
    #arrow-v(cx(3), cy(6) + bh/2, cy(7) - bh/2)

    #node-decision(cx(3), cy(7), [
      #text(size: 5.6pt)[
        queueNode !=\
        nullptr?
      ]
    ])
    #text-label(cx(3) + 5pt, cy(7) + bh/2 + 1pt, "Да")
    #arrow-v(cx(3), cy(7) + bh/2, cy(8) - bh/2)

    #node-process(cx(3), cy(8), [
      #text(size: 5.2pt)[
        edited = node-\>data;\
        node-\>data =\
        prevSnapshot;\
        delete edited
      ]
    ])
    #line-v(cx(3), cy(8) + bh/2, cy(9))

    #node-io(cx(3), cy(10), [
      #text(size: 5.2pt)[
        Вывод:\
        «Редактирование\
        записи отменено»
      ]
    ])
    #comment-right(cx(4), cy(10), 60pt, 34pt, [#text(size: 6pt)[Сообщение об\ отмене\ редактирования]], cx(3) + bw/2)
    #line-v(cx(3), cy(10) + bh/2, cy(12))

    #node-io(cx(3), cy(13), [
      #text(size: 5.4pt)[
        Запись события\
        в logs.txt\
        (logAction)
      ]
    ])
    #comment-bracket-left(cx(2), cy(13), 60pt, 34pt, [#text(size: 6pt)[Фиксация отмены\ в журнале]], cx(3) - bw/2)
    #arrow-v(cx(3), cy(13) + bh/2, cy(14) - 10pt)

    #node-start-end(cx(3), cy(14), "Конец")

    // Общие вертикали слияний главного потока
    #arrow-v(cx(3), cy(9), cy(10) - bh/2)   // слияние EDIT -> вывод EDIT (вход сверху)
    #arrow-v(cx(3), cy(12), cy(13) - bh/2)  // слияние всех веток -> logAction (вход сверху)

    // ==========================================
    // СТОЛБЕЦ 01 (ветка «стек пуст» и шина к Концу), cx(1) = 32pt
    // ==========================================
    #text-label(120pt, cy(3) - 9pt, "Да")
    #line-h(cy(3), cx(3) - bw/2, cx(1))
    #arrow-v(cx(1), cy(3), cy(4) - bh/2)    // вход СВЕРХУ в блок вывода

    #node-io(cx(1), cy(4), [
      #text(size: 5.2pt)[
        Вывод:\
        «Стек отмены\
        пуст»
      ]
    ])
    #comment-right(cx(2), cy(4), 60pt, 34pt, [#text(size: 6pt)[Сообщение при\ пустом стеке\ и выход]], cx(1) + bw/2)

    // Шина ветки «стек пуст»: вниз по X=32pt, затем вливается в общую стрелку
    // logAction -> Конец (единый вход СВЕРХУ в Конец)
    #line-v(cx(1), cy(4) + bh/2, (cy(13) + cy(14)) / 2 + 3.5pt)
    #line-h((cy(13) + cy(14)) / 2 + 3.5pt, cx(1), cx(3))

    // ==========================================
    // СТОЛБЕЦ 02 (ветка UNDO_DELETE), cx(2) = 96pt
    // ==========================================
    #text-label(120pt, cy(6) - 10pt, "Да")
    #line-h(cy(6), cx(3) - bw/2, cx(2))
    #arrow-v(cx(2), cy(6), cy(7) - bh/2)    // вход СВЕРХУ в attachAt

    #node-function(cx(2), cy(7), [
      #text(size: 5.2pt)[
        Возврат записи на\
        прежнюю позицию\
        (list.attachAt)
      ]
    ])
    #arrow-v(cx(2), cy(7) + bh/2, cy(8) - bh/2)

    #node-process(cx(2), cy(8), [
      #text(size: 5.2pt)[
        Пересчёт численности\
        состава клуба:\
        club.staff\_count =\
        list.getCount()
      ]
    ])
    #arrow-v(cx(2), cy(8) + bh/2, cy(9) - bh/2)

    #node-io(cx(2), cy(9), [
      #text(size: 5.2pt)[
        Вывод:\
        «Удаление\
        записи отменено»
      ]
    ])

    // Шина ветки DELETE: вниз по X=96pt до слияния перед logAction
    #line-v(cx(2), cy(9) + bh/2, cy(12))
    #line-h(cy(12), cx(2), cx(3))

    // ==========================================
    // СТОЛБЕЦ 05 (ветка UNDO_ADD), cx(5) = 288pt
    // ==========================================
    #text-label(190pt, cy(5) - 9pt, "Да")
    #line-h(cy(5), cx(3) + bw/2, cx(5))
    #arrow-v(cx(5), cy(5), cy(6) - bh/2)    // вход СВЕРХУ в detach

    #node-function(cx(5), cy(6), [
      #text(size: 5.2pt)[
        node = list.detach(\
        action.queueNode)
      ]
    ])
    #comment-right(cx(6), cy(6), 60pt, 34pt, [#text(size: 6pt)[Отсоединение\ добавленного\ узла]], cx(5) + bw/2)
    #arrow-v(cx(5), cy(6) + bh/2, cy(7) - bh/2)

    #node-decision(cx(5), cy(7), [
      #text(size: 5.8pt)[
        node !=\
        nullptr?
      ]
    ])
    #text-label(cx(5) + 5pt, cy(7) + bh/2 + 1pt, "Да")
    #arrow-v(cx(5), cy(7) + bh/2, cy(8) - bh/2)

    #node-process(cx(5), cy(8), [
      #text(size: 5.2pt)[
        delete node-\>data;\
        delete node
      ]
    ])
    #comment-right(cx(6), cy(8), 60pt, 34pt, [#text(size: 6pt)[Освобождение\ памяти\ узла]], cx(5) + bw/2)
    #line-v(cx(5), cy(8) + bh/2, cy(9))

    #node-process(cx(5), cy(10), [
      #text(size: 5.2pt)[
        club.staff\_count =\
        list.getCount()
      ]
    ])
    #comment-right(cx(6), cy(10), 60pt, 34pt, [#text(size: 6pt)[Обновление\ численности\ состава]], cx(5) + bw/2)
    #arrow-v(cx(5), cy(10) + bh/2, cy(11) - bh/2)

    #node-io(cx(5), cy(11), [
      #text(size: 5.2pt)[
        Вывод:\
        «Добавление\
        записи отменено»
      ]
    ])
    #comment-right(cx(6), cy(11), 60pt, 34pt, [#text(size: 6pt)[Сообщение об\ отмене\ добавления]], cx(5) + bw/2)

    // Обход при node == nullptr (Нет -> справа по X=400pt к слиянию перед staff_count)
    #text-label(315pt, cy(7) - 10pt, "Нет")
    #line-h(cy(7), cx(5) + bw/2, 400pt)
    #line-v(400pt, cy(7), cy(9))
    #line-h(cy(9), 400pt, cx(5))

    // Слияние delete/обхода -> staff_count (вход СВЕРХУ)
    #arrow-v(cx(5), cy(9), cy(10) - bh/2)

    // Шина ветки ADD: вниз по X=288pt до слияния перед logAction
    #line-v(cx(5), cy(11) + bh/2, cy(12))
    #line-h(cy(12), cx(5), cx(3))

    // ==========================================
    // Обход EDIT при queueNode == nullptr (Нет -> по X=224pt к слиянию перед выводом)
    // ==========================================
    #text-label(195pt, cy(7) - 12pt, "Нет")
    #line-h(cy(7), cx(3) + bw/2, 224pt)
    #line-v(224pt, cy(7), cy(9))
    #line-h(cy(9), 224pt, cx(3))

]
