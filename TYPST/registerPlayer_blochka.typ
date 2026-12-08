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
  place(dx: x - w/2, dy: y - h/2, rect(width: w, height: h, stroke: none, fill: none, align(center + horizon, label)))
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


// --- ОТРИСОВКА БЛОК-СХЕМЫ ---
#align(center)[
  #box(width: 525pt, height: 660pt, stroke: none)[ 
    
    // ==========================================
    // ПЕРВАЯ КОЛОНКА (Проверки, цикл, сохранение), X = 130pt
    // ==========================================
    #node-start-end(130pt, 35pt, "Начало")
    #arrow-v(130pt, 47pt, 62pt)

    #node-io(130pt, 87pt, [
      #text(size: 6.5pt)[
        Вх.: list, club,\
        Player\* newPlayer
      ]
    ])
    #comment-bracket-left(50pt, 87pt, 56pt, 50pt, [list – очередь;\ newPlayer –\ новый игрок], 92.5pt)
    #arrow-v(130pt, 112pt, 127pt)

    #node-decision(130pt, 152pt, [
      newPlayer ==\
      nullptr?
    ])
    #text-label(136pt, 179pt, "Нет")
    #arrow-v(130pt, 177pt, 192pt)

    #node-decision(130pt, 217pt, [
      #text(size: 5.8pt)[
        age/number вне\
        границ или\
        salary <= 0?
      ]
    ])
    #comment-bracket-left(50pt, 217pt, 56pt, 50pt, [Проверка\ границ полей\ и оклада], 92.5pt)
    #text-label(136pt, 244pt, "Нет")
    #arrow-v(130pt, 242pt, 257pt)

    #node-process(130pt, 282pt, [
      #text(size: 6.3pt)[
        currentPayroll = 0;\
        cur = list.getBegin()
      ]
    ])
    #comment-bracket-left(50pt, 282pt, 56pt, 50pt, [Иниц. суммы\ зарплат и\ указателя], 92.5pt)
    #arrow-v(130pt, 307pt, 330pt)

    // Цикл while (через ромб с ветками Да / Нет)
    #node-decision(130pt, 355pt, [
      cur !=\
      nullptr?
    ])
    
    // Вход в тело цикла (Да -> влево по X=12, вверх на Y=8 в Колонку 3 X=360)
    #text-label(70pt, 344pt, "Да")
    #line-h(355pt, 22pt, 92.5pt)
    #line-v(22pt, 15pt, 355pt)
    #line-h(15pt, 22pt, 360pt)
    #arrow-v(360pt, 15pt, 40pt)

    // Выход из цикла (Нет -> вниз к проверке бюджета)
    #text-label(136pt, 382pt, "Нет")
    #arrow-v(130pt, 380pt, 400pt)

    #node-decision(130pt, 425pt, [
      #text(size: 5.5pt)[
        currentPayroll +\
        salary >\
        club.total\_budget?
      ]
    ])
    #comment-bracket-left(50pt, 425pt, 56pt, 50pt, [Контроль\ бюджета\ клуба], 92.5pt)
    #text-label(136pt, 452pt, "Нет")
    #arrow-v(130pt, 450pt, 465pt)

    #node-function(130pt, 490pt, [
      #text(size: 6.2pt)[
        list.push\_back(\
        newPlayer);\
        club.staff\_count++
      ]
    ])
    #comment-bracket-left(50pt, 490pt, 56pt, 50pt, [Добавление\ в очередь и\ штат], 92.5pt)
    #arrow-v(130pt, 515pt, 530pt)

    #node-io(130pt, 555pt, [
      #text(size: 6.2pt)[
        Запись события\
        в logs.txt\
        (фамилия, ID)
      ]
    ])
    #comment-bracket-left(50pt, 555pt, 56pt, 50pt, [Запись в\ системный\ журнал], 92.5pt)

    // Выход к Конец (в Колонку 2 на уровень Y = 595pt)
    #line-v(130pt, 580pt, 585pt)
    #arrow-h(585pt, 130pt, 230pt)


    // ==========================================
    // ВТОРАЯ КОЛОНКА (Шина ошибок и ЕДИНЫЙ КОНЕЦ), X = 230pt
    // ==========================================
    
    // Ветви ошибок из Колонки 1 (Да)
    #text-label(172pt, 141pt, "Да")
    #arrow-h(152pt, 167.5pt, 230pt)

    #text-label(172pt, 206pt, "Да")
    #arrow-h(217pt, 167.5pt, 230pt)

    #text-label(172pt, 414pt, "Да")
    #arrow-h(425pt, 167.5pt, 230pt)

    // Общая вертикальная шина ошибок -> вход в блок throw
    #arrow-v(230pt, 65pt, 470pt)

    #node-io(230pt, 495pt, [
      Генерация\
      исключения\
      (throw)
    ])
    
    #line-v(230pt, 520pt, 595pt)
    #arrow-v(230pt, 595pt, 593pt)

    #node-start-end(230pt, 605pt, "Конец")


    // ==========================================
    // ТРЕТЬЯ КОЛОНКА (Тело цикла while), X = 360pt (-15pt)
    // ==========================================
    #node-decision(360pt, 65pt, [
      #text(size: 5.5pt)[
        cur->data->getId() ==\
        newPlayer->\
        getId()?
      ]
    ])
    #comment-right(450pt, 65pt, 80pt, 45pt, [Проверка\ дубликата \ ID], 397.5pt)

    // Если ID совпал (Да -> влево к шине ошибок X=230)
    #text-label(295pt, 54pt, "Да")
    #arrow-h(65pt, 322.5pt, 230pt)

    #text-label(366pt, 92pt, "Нет")
    #arrow-v(360pt, 90pt, 105pt)

    #node-decision(360pt, 130pt, [
      #text(size: 5.2pt)[
        Player\* pl =\
        dynamic\_cast\<Player\*\>\
        (cur->data)?
      ]
    ])
    #comment-bracket-left(291pt, 130pt, 46pt, 45pt, [Проверка\ типа Player], 322.5pt)

    // Если не Player (Нет -> обход справа по X=440 к слиянию перед подсчетом)
    #text-label(401pt, 119pt, "Нет")
    #line-h(130pt, 397.5pt, 420pt)
    #line-v(420pt, 130pt, 240pt)
    #arrow-h(240pt, 420pt, 360pt)

    #text-label(366pt, 157pt, "Да")
    #arrow-v(360pt, 155pt, 170pt)

    #node-decision(360pt, 195pt, [
      #text(size: 5.5pt)[
        pl->getNumber() ==\
        newPlayer->\
        getNumber()?
      ]
    ])

    // Если номер занят (Да -> влево к шине ошибок X=230)
    #text-label(295pt, 184pt, "Да")
    #arrow-h(195pt, 322.5pt, 230pt)

    #text-label(366pt, 222pt, "Нет")
    #arrow-v(360pt, 220pt, 260pt)

    #node-process(360pt, 285pt, [
      #text(size: 5.8pt)[
        currentPayroll +=\
        cur->data->getSalary()
      ]
    ])
    #comment-bracket-left(291pt, 285pt, 46pt, 45pt, [Подсчет\ суммы\ зарплат], 322.5pt)
    #arrow-v(360pt, 310pt, 325pt)

    #node-process(360pt, 350pt, [
      cur = cur->next
    ])
    #comment-bracket-left(291pt, 350pt, 46pt, 45pt, [Переход к\ следующему\ узлу], 322.5pt)

    // Возврат цикла обхода в зазор над ромбом cur != nullptr? (Y = 318pt)
    #line-v(360pt, 375pt, 550pt)
    #line-h(550pt, 360pt, 182pt)
    #line-v(182pt, 550pt, 318pt)
    #arrow-h(318pt, 182pt, 130pt)

  ]
]