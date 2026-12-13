// Настройки страницы под формат А4
#set page(
  paper: "a4",
  flipped: false,
  margin: (x: 1.5cm, y: 1cm),
)
#set text(font: "Times New Roman", lang: "ru", size: 7.5pt)

// --- СТРОГИЕ ПРОПОРЦИИ ГОСТ (a = 1.5b) ---
#let bw = 75pt // Ширина
#let bh = 50pt // Высота

// --- ГЕОМЕТРИЧЕСКИЕ ПРИМИТИВЫ ---

// Начало / Конец 
#let node-start-end(x, y, label) = {
  place(dx: x - bw/2, dy: y - 12pt, rect(width: bw, height: 24pt, radius: 12pt, stroke: 0.8pt, fill: rgb("ffffff"), align(center + horizon, text(weight: "bold", size: 8pt, label))))
}

// Процесс 
#let node-process(x, y, label) = {
  place(dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: 0.8pt, fill: rgb("ffffff"), inset: 1pt, align(center + horizon, label)))
}

// Функция (с двойными краями, 10% от ширины = 7.5pt)
#let node-function(x, y, label) = {
  place(dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: 0.8pt, fill: rgb("ffffff"), inset: 1pt, align(center + horizon, label)))
  place(dx: x - bw/2 + 7.5pt, dy: y - bh/2, line(start: (0pt, 0pt), end: (0pt, bh), stroke: 0.8pt))
  place(dx: x + bw/2 - 7.5pt, dy: y - bh/2, line(start: (0pt, 0pt), end: (0pt, bh), stroke: 0.8pt))
}

// Данные 
#let node-io(x, y, label) = {
  let skew = 10pt
  place(dx: x - bw/2, dy: y - bh/2,
    polygon(fill: rgb("ffffff"), stroke: 0.8pt, (skew, 0pt), (bw, 0pt), (bw - skew, bh), (0pt, bh))
  )
  place(dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: none, fill: none, inset: 2pt, align(center + horizon, label)))
}

// Условие (Ромб)
#let node-decision(x, y, label) = {
  place(dx: x - bw/2, dy: y - bh/2,
    polygon(fill: rgb("ffffff"), stroke: 0.8pt, (bw/2, 0pt), (bw, bh/2), (bw/2, bh), (0pt, bh/2))
  )
  place(dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: none, fill: none, inset: 1pt, align(center + horizon, label)))
}

// Текст "Да/Нет"
#let text-label(x, y, label) = { place(dx: x, dy: y, text(size: 7.5pt, weight: "regular", label)) }

// Комментарии
#let comment-bracket-left(x, y, w, h, label, target-x) = {
  place(dx: x - w/2, dy: y - h/2, rect(width: w, height: h, stroke: none, fill: none, align(right + horizon, label)))
  let bx = x + w/2
  place(dx: bx, dy: y - h/2, line(start: (0pt, 0pt), end: (-4pt, 0pt), stroke: 0.8pt))
  place(dx: bx, dy: y + h/2, line(start: (0pt, 0pt), end: (-4pt, 0pt), stroke: 0.8pt))
  place(dx: bx, dy: y - h/2, line(start: (0pt, 0pt), end: (0pt, h), stroke: 0.8pt))
  place(dx: bx, dy: y, line(start: (0pt, 0pt), end: (target-x - bx, 0pt), stroke: (dash: "dotted", thickness: 0.8pt)))
}

#let comment-right(x, y, w, h, label, target-x) = {
  place(dx: x - w/2, dy: y - h/2, rect(width: w, height: h, stroke: none, fill: none, align(left + horizon, label)))
  place(dx: x - w/2, dy: y - h/2, line(start: (0pt, 0pt), end: (4pt, 0pt), stroke: 0.8pt))
  place(dx: x - w/2, dy: y + h/2, line(start: (0pt, 0pt), end: (4pt, 0pt), stroke: 0.8pt))
  place(dx: x - w/2, dy: y - h/2, line(start: (0pt, 0pt), end: (0pt, h), stroke: 0.8pt))
  place(dx: target-x, dy: y, line(start: (0pt, 0pt), end: ((x - w/2) - target-x, 0pt), stroke: (dash: "dotted", thickness: 0.8pt)))
}

// Линии и стрелки
#let arrow-v(x, y-start, y-end) = {
  place(dx: x, dy: y-start, line(start: (0pt, 0pt), end: (0pt, y-end - y-start), stroke: 0.8pt))
  place(dx: x - 3pt, dy: y-end - 4pt, polygon(fill: black, (0pt, 0pt), (6pt, 0pt), (3pt, 4pt)))
}

#let arrow-h(y, x-start, x-end) = {
  place(dx: x-start, dy: y, line(start: (0pt, 0pt), end: (x-end - x-start, 0pt), stroke: 0.8pt))
  if x-start < x-end { place(dx: x-end - 4pt, dy: y - 3pt, polygon(fill: black, (0pt, 0pt), (0pt, 6pt), (4pt, 3pt))) } 
  else { place(dx: x-end, dy: y - 3pt, polygon(fill: black, (4pt, 0pt), (4pt, 6pt), (0pt, 3pt))) }
}

#let line-v(x, y-start, y-end) = { place(dx: x, dy: y-start, line(start: (0pt, 0pt), end: (0pt, y-end - y-start), stroke: 0.8pt)) }
#let line-h(y, x-start, x-end) = { place(dx: x-start, dy: y, line(start: (0pt, 0pt), end: (x-end - x-start, 0pt), stroke: 0.8pt)) }

// --- ПРОПОРЦИОНАЛЬНАЯ РАЗМЕТКА В СТИЛЕ ГОСТ ---
#let draw-grid-markup(show-cells: false) = {
  let x0 = -4pt
  let y0 = 0pt
  let dx = 52pt
  let dy = 63.5pt
  let cols = 10
  let letters = ("A", "B", "C", "D", "E", "F", "G", "H", "J", "K")

  let ruler-y = -18pt // положение верхней линейки (над схемой)
  let ruler-x = -14pt // положение левой линейки (слева от схемы)

  // (Опционально) тонкая сетка ячеек на фоне
  if show-cells {
    for c in range(cols + 1) {
      place(top + left, dx: x0 + c * dx, dy: y0,
        line(start: (0pt, 0pt), end: (0pt, letters.len() * dy), stroke: 0.3pt + luma(215))
      )
    }
    for r in range(letters.len() + 1) {
      place(top + left, dx: x0, dy: y0 + r * dy,
        line(start: (0pt, 0pt), end: (cols * dx, 0pt), stroke: 0.3pt + luma(215))
      )
    }
  }

  // Верхняя линейка (цифры 01..10)
  place(top + left, dx: x0, dy: ruler-y,
    line(start: (0pt, 0pt), end: (cols * dx, 0pt), stroke: 1.8pt)
  )
  for c in range(cols + 1) {
    let tx = x0 + c * dx
    place(top + left, dx: tx, dy: ruler-y - 4pt,
      line(start: (0pt, 0pt), end: (0pt, 8pt), stroke: 0.8pt)
    )
    if c < cols {
      let num = if c + 1 < 10 { "0" + str(c + 1) } else { str(c + 1) }
      place(top + left, dx: tx, dy: ruler-y + 2pt,
        box(width: dx, height: 12pt, align(center + horizon,
          text(size: 8.5pt, style: "italic", weight: "bold", num)
        ))
      )
    }
  }

  // Левая линейка (буквы A..K)
  place(top + left, dx: ruler-x, dy: y0,
    line(start: (0pt, 0pt), end: (0pt, letters.len() * dy), stroke: 1.8pt)
  )
  for r in range(letters.len() + 1) {
    let ty = y0 + r * dy
    place(top + left, dx: ruler-x - 4pt, dy: ty,
      line(start: (0pt, 0pt), end: (8pt, 0pt), stroke: 0.8pt)
    )
    if r < letters.len() {
      place(top + left, dx: ruler-x + 2pt, dy: ty,
        box(width: 12pt, height: dy, align(center + horizon,
          text(size: 8.5pt, style: "italic", weight: "bold", letters.at(r))
        ))
      )
    }
  }
}

// --- ОТРИСОВКА БЛОК-СХЕМЫ ---
#align(center)[
   #draw-grid-markup(show-cells: false)
  #box(width: 525pt, height: 635pt, stroke: none)[ 
    
    // ==========================================
    // ПЕРВАЯ КОЛОНКА (Инициализация и выход), X = 125pt
    // ==========================================
    #node-start-end(125pt, 30pt, "Начало")
    #arrow-v(125pt, 42pt, 60pt)

    #node-io(125pt, 85pt, [
      Вх.: const\
      Queue\<Person\*\>\&\
      list
    ])
    #comment-bracket-left(48pt, 85pt, 54pt, 50pt, [list – \ очередь\ персонала\ клуба], 87.5pt)
    #arrow-v(125pt, 110pt, 123pt)

    #node-function(125pt, 148pt, [
      fStaff.open();\
      fPlayers.open()
    ])
    #comment-bracket-left(48pt, 148pt, 54pt, 50pt, [Открытие\ бинарных\ файлов], 87.5pt)
    #arrow-v(125pt, 173pt, 186pt)

    #node-decision(125pt, 211pt, [
      #text(size: 6.5pt)[
        !fStaff.is\_open() \
        || !fPlayers.\
        is\_open()?
      ]
    ])
    #text-label(131pt, 237pt, "Нет")
    #arrow-v(125pt, 236pt, 249pt)

    #node-function(125pt, 274pt, [
      cur =\
      list.getBegin()
    ])
    #comment-bracket-left(48pt, 274pt, 54pt, 50pt, [Иниц. указателя\ на начало\ очереди], 87.5pt)
    #arrow-v(125pt, 299pt, 317pt)

    // Цикл обхода очереди
    #node-decision(125pt, 342pt, [
      cur !=\
      nullptr?
    ])
    
    // Вход в тело цикла (Да -> влево по X=12, вверх на Y=12 в Колонку 3 X=330)
    #text-label(68pt, 331pt, "Да")
    #line-h(342pt, 35pt, 87.5pt)
    #line-v(35pt, 12pt, 342pt)
    #line-h(12pt, 35pt, 330pt)
    #arrow-v(330pt, 12pt, 30pt)

    // Выход из цикла (Нет -> вниз к закрытию файлов)
    #text-label(131pt, 368pt, "Нет")
    #arrow-v(125pt, 367pt, 390pt)

    #node-function(125pt, 415pt, [
      fStaff.close();\
      fPlayers.close()
    ])
    #comment-bracket-left(48pt, 415pt, 54pt, 50pt, [Закрытие\ бинарных\ файлов], 87.5pt)

    // Выход к Конец (в Колонку 2 на уровень Y = 470pt)
    #line-v(125pt, 440pt, 470pt)
    #arrow-h(470pt, 125pt, 225pt)


    // ==========================================
    // ВТОРАЯ КОЛОНКА (Ошибка и ЕДИНЫЙ КОНЕЦ), X = 225pt
    // ==========================================
    #text-label(165pt, 200pt, "Да")
    #line-h(211pt, 162.5pt, 225pt)
    #arrow-v(225pt, 211pt, 355pt)

    #node-io(225pt, 380pt, [
      "Ошибка\
      открытия\
      файлов"
    ])
    
    #line-v(225pt, 405pt, 505pt)
    #arrow-v(225pt, 505pt, 518pt)

    #node-start-end(225pt, 530pt, "Конец")


    // ==========================================
    // ТРЕТЬЯ КОЛОНКА (Тело цикла: выбор типа), X = 330pt
    // ==========================================
    #node-decision(330pt, 55pt, [
      #text(size: 5.5pt)[
        Staff\* st =\
        dynamic\_cast\
        \<Staff\*\>(cur->data)?
      ]
    ])
    #comment-bracket-left(255pt, 55pt, 52pt, 45pt, [Проверка\ типа Staff], 292.5pt)
    #text-label(335pt, 81pt, "Нет")
    #arrow-v(330pt, 80pt, 95pt)

    #node-decision(330pt, 120pt, [
      #text(size: 5.5pt)[
        Player\* pl =\
        dynamic\_cast\
        \<Player\*\>(cur->data)?
      ]
    ])
    #comment-bracket-left(255pt, 120pt, 48pt, 45pt, [Проверка\ типа Player], 292.5pt)

    // Если не Player (Нет -> обход по X=375 к слиянию перед cur->next)
    #text-label(369pt, 109pt, "Нет")
    #line-h(120pt, 367.5pt, 383pt)
    #line-v(383pt, 120pt, 530pt)

    #text-label(335pt, 146pt, "Да")
    #arrow-v(330pt, 145pt, 160pt)

    #node-process(330pt, 185pt, [
      Заполнение общих\
      полей PlayerRecord\
      rec (поля pl)
    ])
    #comment-bracket-left(255pt, 185pt, 48pt, 45pt, [Запись ID, ФИО,\ номера, оклада], 292.5pt)
    
    // Стрелка от PlayerRecord к FieldPlayer (вход в Y = 240pt)
    #arrow-v(330pt, 210pt, 240pt)

    // БЛОК 1: FieldPlayer (поднят на 15pt: Y = 265pt)
    #node-decision(330pt, 265pt, [
      #text(size: 5.7pt)[
        FieldPlayer\* fp =\
        dynamic\_cast\
        \<FieldPlayer\*\>(pl)?
      ]
    ])
    #comment-bracket-left(255pt, 265pt, 52pt, 45pt, [Проверка\ полевого\ игрока], 292.5pt)
    #text-label(335pt, 291pt, "Нет")
    #arrow-v(330pt, 290pt, 305pt)

    // БЛОК 2: Goalkeeper (поднят на 15pt: Y = 330pt)
    #node-decision(330pt, 330pt, [
      #text(size: 5.7pt)[
        Goalkeeper\* gk =\
        dynamic\_cast\
        \<Goalkeeper\*\>(pl)?
      ]
    ])
    #comment-bracket-left(255pt, 330pt, 52pt, 45pt, [Проверка\ вратаря], 292.5pt)
    #text-label(335pt, 356pt, "Нет")
    #arrow-v(330pt, 355pt, 420pt)

    #node-io(330pt, 445pt, [
      #text(size: 7pt)[
        fPlayers.write(\&rec,\
        sizeof(PlayerRecord))
      ]
    ])
    #comment-bracket-left(255pt, 445pt, 48pt, 45pt, [Запись игрока в\ бинарный файл], 292.5pt)
    #arrow-v(330pt, 470pt, 545pt)

    #node-process(330pt, 570pt, [
      cur = cur->next
    ])
    #comment-bracket-left(255pt, 570pt, 48pt, 45pt, [Переход к\ следующему\ узлу очереди], 292.5pt)

    // Возврат цикла обхода в зазор над cur != nullptr? (Y = 308pt)
    #line-v(330pt, 595pt, 615pt)
    #line-h(615pt, 330pt, 182pt)
    #line-v(182pt, 615pt, 308pt)
    #arrow-h(308pt, 182pt, 125pt)


    // ==========================================
    // ЧЕТВЕРТАЯ КОЛОНКА (Запись Staff, Field, GK), X = 435pt
    // ==========================================
    
    // Ветвь Staff -> Да
    #text-label(376pt, 44pt, "Да")
    #line-h(55pt, 367.5pt, 435pt)
    #arrow-v(435pt, 55pt, 95pt)
    
    #node-process(435pt, 120pt, [
      Заполнение полей\
      StaffRecord rec
    ])
    #arrow-v(435pt, 145pt, 160pt)

    #node-io(435pt, 185pt, [
        Запись данных\
        сотрудника в\
        staff.bin
    
    ])
    // Спуск по внешней правой шине X = 486pt на слияние перед cur = cur->next
    #line-v(435pt, 210pt, 220pt)
    #arrow-h(220pt, 435pt, 383pt)
    // #line-h(220pt, 435pt, 486pt)
    // #line-v(486pt, 220pt, 530pt)
    // #line-h(530pt, 383pt, 375pt)
    #arrow-h(530pt, 383pt, 330pt)

    // БЛОК 3: Ветвь FieldPlayer -> Да (поднята на 15pt: Y = 265pt)
    #text-label(365pt, 254pt, "Да")
    #arrow-h(265pt, 367.5pt, 397.5pt)
    #node-process(435pt, 265pt, [
        Заполнение\
        полей полевого\
        игрока
      
    ])
    #line-h(265pt, 472.5pt, 478pt)
    #line-v(478pt, 265pt, 400pt)

    // БЛОК 4: Ветвь Goalkeeper -> Да (поднята на 15pt: Y = 330pt)
    #text-label(365pt, 319pt, "Да")
    #arrow-h(330pt, 367.5pt, 397.5pt)
    #node-process(435pt, 330pt, [
       Заполнение\
       полей\
       вратаря
      
    ])
    #line-v(435pt, 355pt, 400pt)

    // Слияние FieldPlayer и Goalkeeper в fPlayers.write() на уровне Y = 420pt
    #line-h(400pt, 478pt, 435pt)
    #arrow-h(400pt, 435pt, 330pt)

  ]
]