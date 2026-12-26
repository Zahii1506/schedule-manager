import React, { useState, useEffect, useMemo } from 'react';
import {
  Calendar,
  Grid,
  Timer,
  Bell,
  FileText,
  Plus,
  Search,
  ArrowUpDown,
  Trash2,
  CheckCircle2,
  Circle,
  Flame,
  AlertTriangle,
  ShieldAlert,
  Play,
  Pause,
  RotateCcw,
  Check,
  Copy,
  Download,
  Upload,
  X,
  MapPin,
  BookOpen,
  Briefcase,
  Sparkles,
  Clock,
} from 'lucide-react';

// ============================================================================
// 1. CÁC LỚP & HÀM NGHIỆP VỤ MÔ PHỎNG C++ OOP (TimeUtils, Priority, File I/O)
// ============================================================================

const TimeUtils = {
  parseTimeToMinutes(timeStr) {
    if (!timeStr || !timeStr.includes(':')) return 0;
    const [hh, mm] = timeStr.split(':').map((n) => parseInt(n, 10));
    if (Number.isNaN(hh) || Number.isNaN(mm)) return 0;
    return hh * 60 + mm;
  },

  formatMinutesToTime(totalMin) {
    let min = totalMin % 1440;
    if (min < 0) min += 1440;
    const hh = String(Math.floor(min / 60)).padStart(2, '0');
    const mm = String(min % 60).padStart(2, '0');
    return `${hh}:${mm}`;
  },

  toAbsoluteMinutes(dateStr, timeStr) {
    let d = 15, m = 12, y = 2026;
    if (dateStr && dateStr.includes('/')) {
      const parts = dateStr.split('/').map((n) => parseInt(n, 10));
      if (parts.length === 3 && parts.every((n) => !Number.isNaN(n))) {
        [d, m, y] = parts;
      }
    }
    const totalDays = y * 365 + m * 31 + d;
    return totalDays * 1440 + this.parseTimeToMinutes(timeStr);
  },

  getDuration(act) {
    const start = this.parseTimeToMinutes(act.startTime);
    const end = this.parseTimeToMinutes(act.endTime);
    const diff = end - start;
    return diff < 0 ? diff + 1440 : diff;
  },

  isOverlapping(a, b) {
    if (!a || !b || a.date !== b.date) return false;
    const s1 = this.parseTimeToMinutes(a.startTime);
    const e1 = this.parseTimeToMinutes(a.endTime);
    const s2 = this.parseTimeToMinutes(b.startTime);
    const e2 = this.parseTimeToMinutes(b.endTime);
    return s1 < e2 && s2 < e1;
  },
};

// Đa hình: calculatePriorityScore() theo từng lớp dẫn xuất của Activity
function calculatePriorityScore(act) {
  switch (act.type) {
    case 'Event':
      return act.isMandatory ? 100.0 : 55.0;

    case 'StudyTask': {
      const weight = Number(act.gradeWeight) || 0;
      const normalizedWeight = weight <= 1.0 ? weight * 100.0 : weight;
      const weightScore = Math.min(normalizedWeight * 0.6, 60.0);

      const dl = act.deadline || `${act.date} 23:59`;
      const dlDate = dl.length >= 10 ? dl.slice(0, 10) : act.date;
      const dlTime = dl.length >= 16 ? dl.slice(11, 16) : '23:59';
      const startAbs = TimeUtils.toAbsoluteMinutes(act.date, act.startTime);
      const dlAbs = TimeUtils.toAbsoluteMinutes(dlDate, dlTime);
      const hoursLeft = (dlAbs - startAbs) / 60;

      let urgencyScore = 10.0;
      if (hoursLeft <= 24) urgencyScore = 40.0;
      else if (hoursLeft <= 72) urgencyScore = 30.0;
      else if (hoursLeft <= 168) urgencyScore = 20.0;

      return Math.min(weightScore + urgencyScore, 100.0);
    }

    case 'WorkTask': {
      let score = 40.0;
      if (act.isUrgent) score += 45.0;
      if ((Number(act.actualMinutesSpent) || 0) === 0) score += 10.0;
      return Math.min(score, 100.0);
    }

    case 'Habit': {
      const streak = Number(act.currentStreak) || 0;
      let score = 35.0 + Math.min(streak * 5.0, 50.0);
      if (!act.isCompleted) score += 10.0;
      return Math.min(score, 100.0);
    }

    default:
      return 0.0;
  }
}

// IRemindable: -30m cho StudyTask, -15m cho Event
function getReminderInfo(act) {
  if (act.type === 'StudyTask') {
    const min = TimeUtils.parseTimeToMinutes(act.startTime) - 30;
    return {
      offsetMinutes: 30,
      reminderTime: `${act.date} ${TimeUtils.formatMinutesToTime(min)}`,
      message: `Sắp đến giờ học môn ${act.subjectName || 'N/A'}: ${act.title} (Deadline: ${act.deadline || 'N/A'})`,
    };
  }
  if (act.type === 'Event') {
    const min = TimeUtils.parseTimeToMinutes(act.startTime) - 15;
    return {
      offsetMinutes: 15,
      reminderTime: `${act.date} ${TimeUtils.formatMinutesToTime(min)}`,
      message: `Sự kiện "${act.title}" tại ${act.location || 'N/A'}${act.isMandatory ? ' [BẮT BUỘC]' : ''}`,
    };
  }
  return null;
}

// FileStorageHandler: định dạng phân cách bằng dấu '|' khớp với toFileString() / loadFromFile()
const FileStorageHandler = {
  toFileString(act) {
    const base = [
      act.type,
      act.id,
      act.title,
      act.date,
      act.startTime,
      act.endTime,
      act.description || '',
      act.isCompleted ? '1' : '0',
    ].join('|');

    if (act.type === 'StudyTask') {
      return `${base}|${act.subjectName || ''}|${act.deadline || ''}|${Number(act.gradeWeight || 0).toFixed(6)}|${Number(act.actualMinutesSpent || 0)}`;
    }
    if (act.type === 'WorkTask') {
      return `${base}|${act.projectName || ''}|${act.isUrgent ? '1' : '0'}|${Number(act.actualMinutesSpent || 0)}`;
    }
    if (act.type === 'Habit') {
      const days = Array.isArray(act.repeatDays) ? act.repeatDays.join(',') : String(act.repeatDays || '');
      return `${base}|${days}|${Number(act.currentStreak || 0)}`;
    }
    if (act.type === 'Event') {
      return `${base}|${act.location || ''}|${act.isMandatory ? '1' : '0'}`;
    }
    return base;
  },

  saveToString(activities) {
    return activities.map((act) => this.toFileString(act)).join('\n');
  },

  loadFromString(content) {
    const lines = content.split(/\r?\n/).filter((l) => l.trim().length > 0);
    const loaded = [];
    const errors = [];

    lines.forEach((line, idx) => {
      const cols = line.split('|');
      if (cols.length < 8) {
        errors.push(`Dòng ${idx + 1}: thiếu cột dữ liệu.`);
        return;
      }
      const [type, id, title, date, startTime, endTime, description, completedFlag] = cols;
      const isCompleted = completedFlag === '1';

      if (type === 'StudyTask' && cols.length >= 12) {
        loaded.push({
          type,
          id,
          title,
          date,
          startTime,
          endTime,
          description,
          isCompleted,
          subjectName: cols[8],
          deadline: cols[9],
          gradeWeight: parseFloat(cols[10]) || 0,
          actualMinutesSpent: parseInt(cols[11], 10) || 0,
        });
      } else if (type === 'WorkTask' && cols.length >= 11) {
        loaded.push({
          type,
          id,
          title,
          date,
          startTime,
          endTime,
          description,
          isCompleted,
          projectName: cols[8],
          isUrgent: cols[9] === '1',
          actualMinutesSpent: parseInt(cols[10], 10) || 0,
        });
      } else if (type === 'Habit' && cols.length >= 10) {
        loaded.push({
          type,
          id,
          title,
          date,
          startTime,
          endTime,
          description,
          isCompleted,
          repeatDays: cols[8] ? cols[8].split(',').map((s) => s.trim()).filter(Boolean) : [],
          currentStreak: parseInt(cols[9], 10) || 0,
        });
      } else if (type === 'Event' && cols.length >= 10) {
        loaded.push({
          type,
          id,
          title,
          date,
          startTime,
          endTime,
          description,
          isCompleted,
          location: cols[8],
          isMandatory: cols[9] === '1',
        });
      } else {
        errors.push(`Dòng ${idx + 1}: loại "${type}" không hợp lệ hoặc thiếu tham số.`);
      }
    });

    return { loaded, errors };
  },
};

// ============================================================================
// 2. DỮ LIỆU MẪU KHỚP VỚI PROJECT C++ OOP
// ============================================================================

const INITIAL_ACTIVITIES = [
  {
    type: 'Event',
    id: 'EV01',
    title: 'Thi cuối kỳ OOP',
    date: '15/12/2026',
    startTime: '08:00',
    endTime: '10:00',
    description: 'Phòng máy C32',
    isCompleted: false,
    location: 'CS1 - Nguyễn Văn Cừ',
    isMandatory: true,
  },
  {
    type: 'StudyTask',
    id: 'ST01',
    title: 'Hoàn thiện Đồ án Quản lý Lịch',
    date: '15/12/2026',
    startTime: '10:30',
    endTime: '12:30',
    description: 'Nộp trên Moodle',
    isCompleted: false,
    subjectName: 'Lập trình Hướng đối tượng',
    deadline: '16/12/2026 23:59',
    gradeWeight: 30.0,
    actualMinutesSpent: 0,
  },
  {
    type: 'WorkTask',
    id: 'WT01',
    title: 'Soạn giáo án Vật lý',
    date: '15/12/2026',
    startTime: '14:00',
    endTime: '16:00',
    description: 'Chuẩn bị bài tập',
    isCompleted: false,
    projectName: 'Dự án gia sư',
    isUrgent: true,
    actualMinutesSpent: 0,
  },
  {
    type: 'Habit',
    id: 'HB01',
    title: 'Chạy bộ buổi chiều',
    date: '15/12/2026',
    startTime: '17:00',
    endTime: '17:45',
    description: 'Duy trì sức khỏe',
    isCompleted: false,
    repeatDays: ['Mon', 'Wed', 'Fri'],
    currentStreak: 8,
  },
];

const TYPE_META = {
  Event: {
    label: 'Event',
    viLabel: 'Sự kiện',
    badgeClass: 'bg-rose-50 text-rose-700 border-rose-200',
    dotClass: 'bg-rose-500',
    icon: MapPin,
  },
  StudyTask: {
    label: 'StudyTask',
    viLabel: 'Học tập',
    badgeClass: 'bg-indigo-50 text-indigo-700 border-indigo-200',
    dotClass: 'bg-indigo-500',
    icon: BookOpen,
  },
  WorkTask: {
    label: 'WorkTask',
    viLabel: 'Công việc',
    badgeClass: 'bg-amber-50 text-amber-700 border-amber-200',
    dotClass: 'bg-amber-500',
    icon: Briefcase,
  },
  Habit: {
    label: 'Habit',
    viLabel: 'Thói quen',
    badgeClass: 'bg-emerald-50 text-emerald-700 border-emerald-200',
    dotClass: 'bg-emerald-500',
    icon: Sparkles,
  },
};

// ============================================================================
// 3. KIỂM TRA XUNG ĐỘT LỊCH TRÌNH (ScheduleConflictException)
// ============================================================================

function evaluateConflicts(candidate, activities) {
  const overlapping = activities.filter(
    (act) => act.id !== candidate.id && TimeUtils.isOverlapping(candidate, act)
  );
  const mandatoryConflicts = overlapping.filter(
    (act) => (act.type === 'Event' && act.isMandatory) || (candidate.type === 'Event' && candidate.isMandatory)
  );

  let exceptionMessage = null;
  if (mandatoryConflicts.length > 0) {
    const first = mandatoryConflicts[0];
    exceptionMessage = `ScheduleConflictException: Hoạt động "${candidate.title || candidate.id}" (${candidate.startTime}-${candidate.endTime}) bị trùng khung giờ với sự kiện bắt buộc "${first.title}" (${first.startTime}-${first.endTime}).`;
  }

  return {
    overlapping,
    mandatoryConflicts,
    exceptionMessage,
  };
}

// ============================================================================
// 4. MODAL THÊM HOẠT ĐỘNG MỚI
// ============================================================================

function AddActivityModal({ isOpen, onClose, activities, defaultDate, onAdd }) {
  const emptyForm = useMemo(
    () => ({
      type: 'StudyTask',
      id: '',
      title: '',
      date: defaultDate || '15/12/2026',
      startTime: '09:00',
      endTime: '10:30',
      description: '',
      isCompleted: false,
      // StudyTask
      subjectName: 'Lập trình Hướng đối tượng',
      deadline: '17/12/2026 23:59',
      gradeWeight: 20,
      actualMinutesSpent: 0,
      // WorkTask
      projectName: 'Dự án cá nhân',
      isUrgent: false,
      // Habit
      repeatDaysText: 'Mon,Wed,Fri',
      currentStreak: 1,
      // Event
      location: 'CS1 - Nguyễn Văn Cừ',
      isMandatory: false,
    }),
    [defaultDate]
  );

  const [form, setForm] = useState(emptyForm);
  const [submitError, setSubmitError] = useState('');

  useEffect(() => {
    if (isOpen) {
      const prefixMap = { Event: 'EV', StudyTask: 'ST', WorkTask: 'WT', Habit: 'HB' };
      const prefix = prefixMap[emptyForm.type] || 'ACT';
      const nextNum = String(activities.length + 1).padStart(2, '0');
      setForm({ ...emptyForm, id: `${prefix}${nextNum}` });
      setSubmitError('');
    }
  }, [isOpen, emptyForm, activities.length]);

  if (!isOpen) return null;

  const candidate = {
    ...form,
    gradeWeight: Number(form.gradeWeight) || 0,
    actualMinutesSpent: Number(form.actualMinutesSpent) || 0,
    currentStreak: Number(form.currentStreak) || 0,
    repeatDays: form.repeatDaysText
      .split(',')
      .map((s) => s.trim())
      .filter(Boolean),
  };

  const conflictInfo = evaluateConflicts(candidate, activities);
  const previewScore = calculatePriorityScore(candidate);

  const handleTypeChange = (newType) => {
    const prefixMap = { Event: 'EV', StudyTask: 'ST', WorkTask: 'WT', Habit: 'HB' };
    const prefix = prefixMap[newType];
    const nextNum = String(activities.length + 1).padStart(2, '0');
    setForm((prev) => ({
      ...prev,
      type: newType,
      id: `${prefix}${nextNum}`,
    }));
    setSubmitError('');
  };

  const handleSubmit = (e) => {
    e.preventDefault();
    if (!form.id.trim() || !form.title.trim()) {
      setSubmitError('Vui lòng nhập đầy đủ Mã (ID) và Tên hoạt động.');
      return;
    }
    if (activities.some((a) => a.id.toLowerCase() === form.id.trim().toLowerCase())) {
      setSubmitError(`Mã hoạt động "${form.id.trim()}" đã tồn tại trong ScheduleManager.`);
      return;
    }
    if (conflictInfo.exceptionMessage) {
      setSubmitError(conflictInfo.exceptionMessage);
      return;
    }
    onAdd(candidate);
    onClose();
  };

  return (
    <div className="fixed inset-0 z-50 flex items-center justify-center bg-slate-900/50 p-4 backdrop-blur-xs">
      <div className="max-h-[92vh] w-full max-w-2xl overflow-y-auto rounded-2xl border border-slate-200 bg-white shadow-2xl">
        <div className="flex items-center justify-between border-b border-slate-100 px-6 py-4">
          <div>
            <h2 className="text-lg font-semibold text-slate-900">Thêm hoạt động mới</h2>
            <p className="text-xs text-slate-500">
              Kiểm tra trùng lịch trực tiếp qua ScheduleManager &amp; ScheduleConflictException
            </p>
          </div>
          <button
            type="button"
            onClick={onClose}
            className="rounded-lg p-1.5 text-slate-400 hover:bg-slate-100 hover:text-slate-700"
          >
            <X className="h-5 w-5" />
          </button>
        </div>

        <form onSubmit={handleSubmit} className="space-y-4 p-6">
          {/* Chọn lớp thực thể */}
          <div>
            <label className="mb-1.5 block text-xs font-medium uppercase tracking-wider text-slate-500">
              Loại thực thể (Kế thừa Activity)
            </label>
            <div className="grid grid-cols-2 gap-2 sm:grid-cols-4">
              {Object.entries(TYPE_META).map(([key, meta]) => {
                const Icon = meta.icon;
                const active = form.type === key;
                return (
                  <button
                    key={key}
                    type="button"
                    onClick={() => handleTypeChange(key)}
                    className={`flex items-center justify-center gap-2 rounded-xl border px-3 py-2.5 text-sm font-medium transition ${
                      active
                        ? 'border-slate-900 bg-slate-900 text-white shadow-xs'
                        : 'border-slate-200 bg-white text-slate-700 hover:bg-slate-50'
                    }`}
                  >
                    <Icon className="h-4 w-4" />
                    {meta.viLabel}
                  </button>
                );
              })}
            </div>
          </div>

          {/* Cảnh báo xung đột trực tiếp */}
          {conflictInfo.exceptionMessage && (
            <div className="flex items-start gap-3 rounded-xl border border-rose-300 bg-rose-50 p-3.5 text-sm text-rose-800">
              <ShieldAlert className="mt-0.5 h-5 w-5 shrink-0 text-rose-600" />
              <div>
                <div className="font-semibold">Bị chặn bởi ScheduleConflictException</div>
                <div className="mt-0.5 text-xs leading-relaxed">{conflictInfo.exceptionMessage}</div>
              </div>
            </div>
          )}

          {!conflictInfo.exceptionMessage && conflictInfo.overlapping.length > 0 && (
            <div className="flex items-start gap-3 rounded-xl border border-amber-300 bg-amber-50 p-3.5 text-sm text-amber-900">
              <AlertTriangle className="mt-0.5 h-5 w-5 shrink-0 text-amber-600" />
              <div>
                <div className="font-semibold">Cảnh báo trùng lịch không bắt buộc</div>
                <div className="mt-0.5 text-xs">
                  Trùng khung giờ với:{' '}
                  {conflictInfo.overlapping.map((o) => `${o.id} (${o.title})`).join(', ')}. Vẫn có thể thêm.
                </div>
              </div>
            </div>
          )}

          {submitError && (
            <div className="rounded-xl border border-red-200 bg-red-50 px-3.5 py-2.5 text-xs font-medium text-red-700">
              {submitError}
            </div>
          )}

          {/* Thuộc tính chung (protected Activity) */}
          <div className="grid grid-cols-1 gap-4 sm:grid-cols-3">
            <div>
              <label className="mb-1 block text-xs font-medium text-slate-700">Mã ID</label>
              <input
                type="text"
                value={form.id}
                onChange={(e) => setForm({ ...form, id: e.target.value })}
                className="w-full rounded-xl border border-slate-200 px-3 py-2 text-sm focus:border-slate-900 focus:outline-none"
                placeholder="VD: EV02"
              />
            </div>
            <div className="sm:col-span-2">
              <label className="mb-1 block text-xs font-medium text-slate-700">Tên hoạt động</label>
              <input
                type="text"
                value={form.title}
                onChange={(e) => setForm({ ...form, title: e.target.value })}
                className="w-full rounded-xl border border-slate-200 px-3 py-2 text-sm focus:border-slate-900 focus:outline-none"
                placeholder="VD: Họp nhóm đồ án OOP"
              />
            </div>
          </div>

          <div className="grid grid-cols-1 gap-4 sm:grid-cols-3">
            <div>
              <label className="mb-1 block text-xs font-medium text-slate-700">Ngày (DD/MM/YYYY)</label>
              <input
                type="text"
                value={form.date}
                onChange={(e) => setForm({ ...form, date: e.target.value })}
                className="w-full rounded-xl border border-slate-200 px-3 py-2 text-sm focus:border-slate-900 focus:outline-none"
              />
            </div>
            <div>
              <label className="mb-1 block text-xs font-medium text-slate-700">Bắt đầu (HH:MM)</label>
              <input
                type="time"
                value={form.startTime}
                onChange={(e) => setForm({ ...form, startTime: e.target.value })}
                className="w-full rounded-xl border border-slate-200 px-3 py-2 text-sm focus:border-slate-900 focus:outline-none"
              />
            </div>
            <div>
              <label className="mb-1 block text-xs font-medium text-slate-700">Kết thúc (HH:MM)</label>
              <input
                type="time"
                value={form.endTime}
                onChange={(e) => setForm({ ...form, endTime: e.target.value })}
                className="w-full rounded-xl border border-slate-200 px-3 py-2 text-sm focus:border-slate-900 focus:outline-none"
              />
            </div>
          </div>

          {/* Thuộc tính riêng theo lớp con */}
          {form.type === 'StudyTask' && (
            <div className="grid grid-cols-1 gap-4 rounded-xl border border-indigo-100 bg-indigo-50/40 p-4 sm:grid-cols-3">
              <div>
                <label className="mb-1 block text-xs font-medium text-slate-700">Môn học</label>
                <input
                  type="text"
                  value={form.subjectName}
                  onChange={(e) => setForm({ ...form, subjectName: e.target.value })}
                  className="w-full rounded-xl border border-slate-200 bg-white px-3 py-2 text-sm"
                />
              </div>
              <div>
                <label className="mb-1 block text-xs font-medium text-slate-700">Deadline</label>
                <input
                  type="text"
                  value={form.deadline}
                  onChange={(e) => setForm({ ...form, deadline: e.target.value })}
                  className="w-full rounded-xl border border-slate-200 bg-white px-3 py-2 text-sm"
                  placeholder="DD/MM/YYYY HH:MM"
                />
              </div>
              <div>
                <label className="mb-1 block text-xs font-medium text-slate-700">Trọng số điểm (%)</label>
                <input
                  type="number"
                  min="0"
                  max="100"
                  value={form.gradeWeight}
                  onChange={(e) => setForm({ ...form, gradeWeight: e.target.value })}
                  className="w-full rounded-xl border border-slate-200 bg-white px-3 py-2 text-sm"
                />
              </div>
            </div>
          )}

          {form.type === 'WorkTask' && (
            <div className="grid grid-cols-1 gap-4 rounded-xl border border-amber-100 bg-amber-50/40 p-4 sm:grid-cols-2">
              <div>
                <label className="mb-1 block text-xs font-medium text-slate-700">Tên dự án</label>
                <input
                  type="text"
                  value={form.projectName}
                  onChange={(e) => setForm({ ...form, projectName: e.target.value })}
                  className="w-full rounded-xl border border-slate-200 bg-white px-3 py-2 text-sm"
                />
              </div>
              <div className="flex items-end pb-2">
                <label className="flex cursor-pointer items-center gap-2 text-sm font-medium text-slate-800">
                  <input
                    type="checkbox"
                    checked={form.isUrgent}
                    onChange={(e) => setForm({ ...form, isUrgent: e.target.checked })}
                    className="h-4 w-4 rounded border-slate-300"
                  />
                  Khẩn cấp (isUrgent)
                </label>
              </div>
            </div>
          )}

          {form.type === 'Habit' && (
            <div className="grid grid-cols-1 gap-4 rounded-xl border border-emerald-100 bg-emerald-50/40 p-4 sm:grid-cols-2">
              <div>
                <label className="mb-1 block text-xs font-medium text-slate-700">Các thứ lặp lại</label>
                <input
                  type="text"
                  value={form.repeatDaysText}
                  onChange={(e) => setForm({ ...form, repeatDaysText: e.target.value })}
                  className="w-full rounded-xl border border-slate-200 bg-white px-3 py-2 text-sm"
                  placeholder="Mon,Wed,Fri"
                />
              </div>
              <div>
                <label className="mb-1 block text-xs font-medium text-slate-700">Streak hiện tại (ngày)</label>
                <input
                  type="number"
                  min="0"
                  value={form.currentStreak}
                  onChange={(e) => setForm({ ...form, currentStreak: e.target.value })}
                  className="w-full rounded-xl border border-slate-200 bg-white px-3 py-2 text-sm"
                />
              </div>
            </div>
          )}

          {form.type === 'Event' && (
            <div className="grid grid-cols-1 gap-4 rounded-xl border border-rose-100 bg-rose-50/40 p-4 sm:grid-cols-2">
              <div>
                <label className="mb-1 block text-xs font-medium text-slate-700">Địa điểm</label>
                <input
                  type="text"
                  value={form.location}
                  onChange={(e) => setForm({ ...form, location: e.target.value })}
                  className="w-full rounded-xl border border-slate-200 bg-white px-3 py-2 text-sm"
                />
              </div>
              <div className="flex items-end pb-2">
                <label className="flex cursor-pointer items-center gap-2 text-sm font-medium text-rose-800">
                  <input
                    type="checkbox"
                    checked={form.isMandatory}
                    onChange={(e) => setForm({ ...form, isMandatory: e.target.checked })}
                    className="h-4 w-4 rounded border-rose-300"
                  />
                  Sự kiện bắt buộc (isMandatory = 100.0đ)
                </label>
              </div>
            </div>
          )}

          <div>
            <label className="mb-1 block text-xs font-medium text-slate-700">Mô tả / Ghi chú</label>
            <input
              type="text"
              value={form.description}
              onChange={(e) => setForm({ ...form, description: e.target.value })}
              className="w-full rounded-xl border border-slate-200 px-3 py-2 text-sm focus:border-slate-900 focus:outline-none"
              placeholder="Ghi chú thêm..."
            />
          </div>

          <div className="flex flex-wrap items-center justify-between gap-3 border-t border-slate-100 pt-4">
            <div className="text-xs text-slate-500">
              Điểm ưu tiên dự kiến:{' '}
              <span className="font-semibold text-slate-900">{previewScore.toFixed(1)}</span>
            </div>
            <div className="flex items-center gap-2">
              <button
                type="button"
                onClick={onClose}
                className="rounded-xl border border-slate-200 px-4 py-2 text-sm font-medium text-slate-700 hover:bg-slate-50"
              >
                Hủy
              </button>
              <button
                type="submit"
                disabled={Boolean(conflictInfo.exceptionMessage)}
                className="rounded-xl bg-slate-900 px-4 py-2 text-sm font-medium text-white transition hover:bg-slate-800 disabled:cursor-not-allowed disabled:opacity-40"
              >
                Thêm vào ScheduleManager
              </button>
            </div>
          </div>
        </form>
      </div>
    </div>
  );
}

// ============================================================================
// 5. ỨNG DỤNG CHÍNH
// ============================================================================

export default function App() {
  const [activities, setActivities] = useState(INITIAL_ACTIVITIES);
  const [activeTab, setActiveTab] = useState('schedule'); // schedule | eisenhower | pomodoro | reminders | storage
  const [sortStrategy, setSortStrategy] = useState('time'); // time | priority
  const [dateFilter, setDateFilter] = useState('ALL');
  const [searchQuery, setSearchQuery] = useState('');
  const [isAddOpen, setIsAddOpen] = useState(false);
  const [toast, setToast] = useState(null);

  // Pomodoro state
  const [workDuration, setWorkDuration] = useState(25);
  const [breakDuration, setBreakDuration] = useState(5);
  const [pomodoroMode, setPomodoroMode] = useState('work'); // work | break
  const [secondsLeft, setSecondsLeft] = useState(25 * 60);
  const [isRunning, setIsRunning] = useState(false);
  const [selectedTaskId, setSelectedTaskId] = useState('WT01');

  // FileStorageHandler state
  const [fileText, setFileText] = useState(() => FileStorageHandler.saveToString(INITIAL_ACTIVITIES));
  const [importReport, setImportReport] = useState(null);

  const showToast = (type, message) => {
    setToast({ type, message });
    setTimeout(() => {
      setToast((curr) => (curr && curr.message === message ? null : curr));
    }, 3800);
  };

  // Đếm ngược Pomodoro
  useEffect(() => {
    if (!isRunning) return;
    const interval = setInterval(() => {
      setSecondsLeft((prev) => {
        if (prev <= 1) {
          setIsRunning(false);
          return 0;
        }
        return prev - 1;
      });
    }, 1000);
    return () => clearInterval(interval);
  }, [isRunning]);

  // Đồng bộ fileText khi danh sách thay đổi (nếu người dùng chưa tự sửa thủ công khi đang ở tab storage)
  useEffect(() => {
    if (activeTab !== 'storage') {
      setFileText(FileStorageHandler.saveToString(activities));
    }
  }, [activities, activeTab]);

  const uniqueDates = useMemo(() => {
    const set = new Set(activities.map((a) => a.date).filter(Boolean));
    return ['ALL', ...Array.from(set)];
  }, [activities]);

  // ISortStrategy: Theo thời gian / Theo độ ưu tiên
  const sortedActivities = useMemo(() => {
    const q = searchQuery.trim().toLowerCase();
    const filtered = activities.filter((act) => {
      const matchDate = dateFilter === 'ALL' || act.date === dateFilter;
      const matchQuery =
        !q ||
        act.id.toLowerCase().includes(q) ||
        act.title.toLowerCase().includes(q) ||
        (act.description || '').toLowerCase().includes(q) ||
        (act.subjectName || '').toLowerCase().includes(q) ||
        (act.projectName || '').toLowerCase().includes(q) ||
        (act.location || '').toLowerCase().includes(q);
      return matchDate && matchQuery;
    });

    return [...filtered].sort((a, b) => {
      if (sortStrategy === 'priority') {
        return calculatePriorityScore(b) - calculatePriorityScore(a);
      }
      return (
        TimeUtils.toAbsoluteMinutes(a.date, a.startTime) -
        TimeUtils.toAbsoluteMinutes(b.date, b.startTime)
      );
    });
  }, [activities, dateFilter, searchQuery, sortStrategy]);

  const pomodoroTasks = useMemo(
    () => activities.filter((a) => a.type === 'StudyTask' || a.type === 'WorkTask'),
    [activities]
  );

  // Ma trận Eisenhower theo ngưỡng >=80, >=55, >=40, <40
  const eisenhowerMatrix = useMemo(() => {
    const q1 = [], q2 = [], q3 = [], q4 = [];
    activities.forEach((act) => {
      const score = calculatePriorityScore(act);
      if (score >= 80.0) q1.push(act);
      else if (score >= 55.0) q2.push(act);
      else if (score >= 40.0) q3.push(act);
      else q4.push(act);
    });
    return { q1, q2, q3, q4 };
  }, [activities]);

  const reminders = useMemo(
    () =>
      activities
        .filter((a) => a.type === 'StudyTask' || a.type === 'Event')
        .map((a) => ({ activity: a, info: getReminderInfo(a) })),
    [activities]
  );

  const handleAddActivity = (newAct) => {
    const check = evaluateConflicts(newAct, activities);
    if (check.exceptionMessage) {
      showToast('error', check.exceptionMessage);
      return;
    }
    setActivities((prev) => [...prev, newAct]);
    if (check.overlapping.length > 0) {
      showToast(
        'warning',
        `Đã thêm ${newAct.id} (cảnh báo trùng ${check.overlapping.length} hoạt động không bắt buộc).`
      );
    } else {
      showToast('success', `Đã thêm ${newAct.id} - ${newAct.title}.`);
    }
  };

  const handleDeleteActivity = (id) => {
    setActivities((prev) => prev.filter((a) => a.id !== id));
    showToast('info', `Đã xóa hoạt động ${id}.`);
  };

  const handleToggleComplete = (id) => {
    setActivities((prev) =>
      prev.map((a) => (a.id === id ? { ...a, isCompleted: !a.isCompleted } : a))
    );
  };

  const handleCompleteHabitToday = (id) => {
    setActivities((prev) =>
      prev.map((a) =>
        a.id === id
          ? { ...a, currentStreak: (Number(a.currentStreak) || 0) + 1, isCompleted: true }
          : a
      )
    );
    showToast('success', `Đã tăng chuỗi streak cho Habit ${id}.`);
  };

  const handleOpenPomodoroForTask = (id) => {
    setSelectedTaskId(id);
    setPomodoroMode('work');
    setSecondsLeft(workDuration * 60);
    setIsRunning(false);
    setActiveTab('pomodoro');
  };

  const handleCompletePomodoroSession = () => {
    const task = activities.find((a) => a.id === selectedTaskId);
    if (!task || (task.type !== 'StudyTask' && task.type !== 'WorkTask')) {
      showToast('error', 'Vui lòng chọn StudyTask hoặc WorkTask hợp lệ.');
      return;
    }
    setActivities((prev) =>
      prev.map((a) =>
        a.id === selectedTaskId
          ? { ...a, actualMinutesSpent: (Number(a.actualMinutesSpent) || 0) + workDuration }
          : a
      )
    );
    setIsRunning(false);
    setPomodoroMode('break');
    setSecondsLeft(breakDuration * 60);
    showToast(
      'success',
      `Đã cộng +${workDuration} phút Pomodoro vào ${task.id} (${task.title}). Chuyển sang nghỉ ${breakDuration} phút.`
    );
  };

  const handleCopyFileText = async () => {
    try {
      await navigator.clipboard.writeText(fileText);
      showToast('success', 'Đã sao chép nội dung định dạng | vào clipboard.');
    } catch {
      showToast('warning', 'Không thể tự động sao chép, hãy copy trực tiếp từ vùng văn bản.');
    }
  };

  const handleDownloadFile = () => {
    const blob = new Blob([fileText], { type: 'text/plain;charset=utf-8' });
    const url = URL.createObjectURL(blob);
    const link = document.createElement('a');
    link.href = url;
    link.download = 'schedule_data.txt';
    link.click();
    URL.revokeObjectURL(url);
    showToast('success', 'Đã tải xuống schedule_data.txt.');
  };

  const handleImportFileText = () => {
    const { loaded, errors } = FileStorageHandler.loadFromString(fileText);
    const accepted = [];
    const conflictErrors = [...errors];

    loaded.forEach((item) => {
      const check = evaluateConflicts(item, accepted);
      if (check.exceptionMessage) {
        conflictErrors.push(check.exceptionMessage);
      } else {
        accepted.push(item);
      }
    });

    setActivities(accepted);
    setImportReport({ loadedCount: accepted.length, errors: conflictErrors });
    showToast('success', `Đã nạp ${accepted.length} hoạt động từ FileStorageHandler.`);
  };

  const navItems = [
    { id: 'schedule', label: 'Lịch trình', icon: Calendar, badge: activities.length },
    { id: 'eisenhower', label: 'Ma trận Eisenhower', icon: Grid },
    { id: 'pomodoro', label: 'Pomodoro', icon: Timer, badge: `${workDuration}m` },
    { id: 'reminders', label: 'Nhắc nhở', icon: Bell, badge: reminders.length },
    { id: 'storage', label: 'Lưu/Đọc file |', icon: FileText },
  ];

  const mm = String(Math.floor(secondsLeft / 60)).padStart(2, '0');
  const ss = String(secondsLeft % 60).padStart(2, '0');

  return (
    <div className="min-h-screen bg-slate-50 text-slate-900">
      {/* Toast thông báo */}
      {toast && (
        <div
          className={`fixed bottom-5 right-5 z-50 flex max-w-md items-center gap-2.5 rounded-xl border px-4 py-3 text-sm font-medium shadow-lg ${
            toast.type === 'error'
              ? 'border-rose-300 bg-rose-600 text-white'
              : toast.type === 'warning'
              ? 'border-amber-300 bg-amber-500 text-white'
              : 'border-slate-800 bg-slate-900 text-white'
          }`}
        >
          {toast.type === 'error' ? (
            <ShieldAlert className="h-4 w-4 shrink-0" />
          ) : toast.type === 'warning' ? (
            <AlertTriangle className="h-4 w-4 shrink-0" />
          ) : (
            <CheckCircle2 className="h-4 w-4 shrink-0 text-emerald-400" />
          )}
          <span>{toast.message}</span>
        </div>
      )}

      <div className="mx-auto flex max-w-7xl flex-col lg:flex-row">
        {/* Sidebar trái */}
        <aside className="w-full border-b border-slate-200 bg-white lg:min-h-screen lg:w-64 lg:shrink-0 lg:border-b-0 lg:border-r">
          <div className="flex items-center justify-between border-b border-slate-100 px-5 py-4">
            <div>
              <div className="flex items-center gap-2">
                <span className="inline-flex h-8 w-8 items-center justify-center rounded-xl bg-slate-900 text-sm font-bold text-white">
                  OOP
                </span>
                <div>
                  <h1 className="text-sm font-bold tracking-tight text-slate-900">ScheduleManager</h1>
                  <p className="text-[11px] text-slate-500">C++ OOP Timetable UI</p>
                </div>
              </div>
            </div>
            <span className="rounded-full bg-emerald-50 px-2 py-0.5 text-[10px] font-semibold text-emerald-700">
              Singleton
            </span>
          </div>

          <nav className="flex gap-1 overflow-x-auto p-3 lg:flex-col lg:gap-1.5">
            {navItems.map((item) => {
              const Icon = item.icon;
              const active = activeTab === item.id;
              return (
                <button
                  key={item.id}
                  type="button"
                  onClick={() => setActiveTab(item.id)}
                  className={`flex shrink-0 items-center justify-between gap-2 rounded-xl px-3.5 py-2.5 text-sm font-medium transition ${
                    active
                      ? 'bg-slate-900 text-white shadow-xs'
                      : 'text-slate-600 hover:bg-slate-100 hover:text-slate-900'
                  }`}
                >
                  <span className="flex items-center gap-2.5">
                    <Icon className="h-4 w-4" />
                    {item.label}
                  </span>
                  {item.badge !== undefined && (
                    <span
                      className={`rounded-full px-2 py-0.5 text-[11px] font-semibold ${
                        active ? 'bg-white/15 text-white' : 'bg-slate-100 text-slate-600'
                      }`}
                    >
                      {item.badge}
                    </span>
                  )}
                </button>
              );
            })}
          </nav>

          <div className="hidden border-t border-slate-100 p-4 lg:block">
            <div className="rounded-xl bg-slate-50 p-3 text-xs text-slate-600">
              <div className="font-semibold text-slate-800">Tổng quan phiên</div>
              <div className="mt-2 space-y-1">
                <div className="flex justify-between">
                  <span>Hoạt động:</span>
                  <span className="font-semibold text-slate-900">{activities.length}</span>
                </div>
                <div className="flex justify-between">
                  <span>Hoàn thành:</span>
                  <span className="font-semibold text-emerald-700">
                    {activities.filter((a) => a.isCompleted).length}
                  </span>
                </div>
                <div className="flex justify-between">
                  <span>Sự kiện bắt buộc:</span>
                  <span className="font-semibold text-rose-700">
                    {activities.filter((a) => a.type === 'Event' && a.isMandatory).length}
                  </span>
                </div>
              </div>
            </div>
          </div>
        </aside>

        {/* Nội dung chính */}
        <div className="flex min-w-0 flex-1 flex-col">
          {/* Top Header */}
          <header className="sticky top-0 z-20 border-b border-slate-200 bg-white/95 backdrop-blur-xs">
            <div className="flex flex-wrap items-center justify-between gap-3 px-4 py-3.5 sm:px-6">
              <div className="flex flex-1 flex-wrap items-center gap-2.5">
                <div className="relative min-w-[200px] flex-1 sm:max-w-xs">
                  <Search className="pointer-events-none absolute left-3 top-1/2 h-4 w-4 -translate-y-1/2 text-slate-400" />
                  <input
                    type="text"
                    value={searchQuery}
                    onChange={(e) => setSearchQuery(e.target.value)}
                    placeholder="Tìm ID, tên, môn, dự án..."
                    className="w-full rounded-xl border border-slate-200 bg-slate-50 py-2 pl-9 pr-3 text-sm focus:border-slate-900 focus:bg-white focus:outline-none"
                  />
                </div>

                <select
                  value={dateFilter}
                  onChange={(e) => setDateFilter(e.target.value)}
                  className="rounded-xl border border-slate-200 bg-white px-3 py-2 text-sm font-medium text-slate-700 focus:border-slate-900 focus:outline-none"
                >
                  {uniqueDates.map((d) => (
                    <option key={d} value={d}>
                      {d === 'ALL' ? 'Tất cả ngày' : d}
                    </option>
                  ))}
                </select>

                <button
                  type="button"
                  onClick={() =>
                    setSortStrategy((prev) => (prev === 'time' ? 'priority' : 'time'))
                  }
                  className="flex items-center gap-1.5 rounded-xl border border-slate-200 bg-white px-3 py-2 text-sm font-medium text-slate-700 hover:bg-slate-50"
                  title="Chuyển đổi ISortStrategy"
                >
                  <ArrowUpDown className="h-4 w-4 text-slate-500" />
                  {sortStrategy === 'time' ? 'Theo thời gian' : 'Theo độ ưu tiên'}
                </button>
              </div>

              <button
                type="button"
                onClick={() => setIsAddOpen(true)}
                className="flex items-center gap-2 rounded-xl bg-slate-900 px-4 py-2 text-sm font-semibold text-white shadow-xs transition hover:bg-slate-800"
              >
                <Plus className="h-4 w-4" />
                Thêm hoạt động
              </button>
            </div>
          </header>

          <main className="flex-1 p-4 sm:p-6">
            {/* 1. LỊCH TRÌNH */}
            {activeTab === 'schedule' && (
              <div className="space-y-4">
                <div className="flex flex-wrap items-center justify-between gap-2">
                  <div>
                    <h2 className="text-xl font-bold text-slate-900">Lịch trình cá nhân</h2>
                    <p className="text-xs text-slate-500">
                      Chiến lược hiện tại:{' '}
                      <span className="font-semibold text-slate-700">
                        {sortStrategy === 'time' ? 'SortByTimeStrategy' : 'SortByPriorityStrategy'}
                      </span>
                    </p>
                  </div>
                </div>

                {sortedActivities.length === 0 ? (
                  <div className="rounded-2xl border border-dashed border-slate-300 bg-white p-10 text-center text-sm text-slate-500">
                    Không có hoạt động nào khớp với bộ lọc hiện tại.
                  </div>
                ) : (
                  <div className="grid grid-cols-1 gap-3.5">
                    {sortedActivities.map((act) => {
                      const meta = TYPE_META[act.type] || TYPE_META.Event;
                      const Icon = meta.icon;
                      const score = calculatePriorityScore(act);
                      const duration = TimeUtils.getDuration(act);
                      const reminder = getReminderInfo(act);

                      return (
                        <div
                          key={act.id}
                          className={`group rounded-2xl border bg-white p-4 shadow-2xs transition hover:shadow-md ${
                            act.type === 'Event' && act.isMandatory
                              ? 'border-rose-200 ring-1 ring-rose-100'
                              : 'border-slate-200'
                          }`}
                        >
                          <div className="flex flex-col gap-3 sm:flex-row sm:items-start sm:justify-between">
                            <div className="flex items-start gap-3">
                              <button
                                type="button"
                                onClick={() => handleToggleComplete(act.id)}
                                className="mt-0.5 text-slate-400 hover:text-emerald-600"
                                title="Đổi trạng thái hoàn thành"
                              >
                                {act.isCompleted ? (
                                  <CheckCircle2 className="h-5 w-5 text-emerald-600" />
                                ) : (
                                  <Circle className="h-5 w-5" />
                                )}
                              </button>

                              <div className="space-y-1.5">
                                <div className="flex flex-wrap items-center gap-2">
                                  <span className="rounded-md bg-slate-100 px-2 py-0.5 font-mono text-xs font-semibold text-slate-700">
                                    {act.id}
                                  </span>
                                  <span
                                    className={`inline-flex items-center gap-1 rounded-full border px-2.5 py-0.5 text-xs font-semibold ${meta.badgeClass}`}
                                  >
                                    <Icon className="h-3.5 w-3.5" />
                                    {meta.label}
                                  </span>
                                  {act.type === 'Event' && act.isMandatory && (
                                    <span className="rounded-full bg-rose-600 px-2 py-0.5 text-[11px] font-semibold text-white">
                                      Bắt buộc
                                    </span>
                                  )}
                                  {act.type === 'WorkTask' && act.isUrgent && (
                                    <span className="rounded-full bg-amber-100 px-2 py-0.5 text-[11px] font-semibold text-amber-800">
                                      Khẩn cấp
                                    </span>
                                  )}
                                  <span
                                    className={`text-base font-semibold ${
                                      act.isCompleted ? 'text-slate-400 line-through' : 'text-slate-900'
                                    }`}
                                  >
                                    {act.title}
                                  </span>
                                </div>

                                <div className="flex flex-wrap items-center gap-x-4 gap-y-1 text-xs text-slate-600">
                                  <span className="inline-flex items-center gap-1">
                                    <Clock className="h-3.5 w-3.5 text-slate-400" />
                                    {act.date} • {act.startTime}–{act.endTime} ({duration} phút)
                                  </span>

                                  {act.type === 'Event' && (
                                    <span>Địa điểm: {act.location}</span>
                                  )}
                                  {act.type === 'StudyTask' && (
                                    <span>
                                      Môn: {act.subjectName} • Deadline: {act.deadline} • Trọng số:{' '}
                                      {act.gradeWeight}% • Pomodoro: {act.actualMinutesSpent || 0}m
                                    </span>
                                  )}
                                  {act.type === 'WorkTask' && (
                                    <span>
                                      Dự án: {act.projectName} • Pomodoro: {act.actualMinutesSpent || 0}m
                                    </span>
                                  )}
                                  {act.type === 'Habit' && (
                                    <span className="inline-flex items-center gap-1 text-emerald-700 font-medium">
                                      <Flame className="h-3.5 w-3.5" />
                                      Streak {act.currentStreak} ngày ({(act.repeatDays || []).join(',')})
                                    </span>
                                  )}
                                </div>

                                {act.description && (
                                  <p className="text-xs text-slate-500">{act.description}</p>
                                )}

                                {reminder && (
                                  <div className="inline-flex items-center gap-1.5 rounded-lg bg-slate-50 px-2.5 py-1 text-[11px] text-slate-600">
                                    <Bell className="h-3 w-3 text-indigo-500" />
                                    IRemindable (-{reminder.offsetMinutes}m): {reminder.reminderTime}
                                  </div>
                                )}
                              </div>
                            </div>

                            <div className="flex flex-wrap items-center gap-2 sm:justify-end">
                              <div className="mr-1 rounded-xl bg-slate-900 px-3 py-1.5 text-right text-white">
                                <div className="text-[10px] uppercase tracking-wider text-slate-400">
                                  Ưu tiên
                                </div>
                                <div className="font-mono text-sm font-bold">{score.toFixed(1)}</div>
                              </div>

                              {act.type === 'Habit' && (
                                <button
                                  type="button"
                                  onClick={() => handleCompleteHabitToday(act.id)}
                                  className="inline-flex items-center gap-1.5 rounded-xl border border-emerald-200 bg-emerald-50 px-3 py-2 text-xs font-semibold text-emerald-700 hover:bg-emerald-100"
                                >
                                  <Flame className="h-3.5 w-3.5" />
                                  Hoàn thành hôm nay
                                </button>
                              )}

                              {(act.type === 'StudyTask' || act.type === 'WorkTask') && (
                                <button
                                  type="button"
                                  onClick={() => handleOpenPomodoroForTask(act.id)}
                                  className="inline-flex items-center gap-1.5 rounded-xl border border-indigo-200 bg-indigo-50 px-3 py-2 text-xs font-semibold text-indigo-700 hover:bg-indigo-100"
                                >
                                  <Timer className="h-3.5 w-3.5" />
                                  Pomodoro
                                </button>
                              )}

                              <button
                                type="button"
                                onClick={() => handleDeleteActivity(act.id)}
                                className="rounded-xl border border-slate-200 p-2 text-slate-500 hover:border-rose-200 hover:bg-rose-50 hover:text-rose-600"
                                title="Xóa hoạt động"
                              >
                                <Trash2 className="h-4 w-4" />
                              </button>
                            </div>
                          </div>
                        </div>
                      );
                    })}
                  </div>
                )}
              </div>
            )}

            {/* 2. MA TRẬN EISENHOWER */}
            {activeTab === 'eisenhower' && (
              <div className="space-y-4">
                <div>
                  <h2 className="text-xl font-bold text-slate-900">Ma trận Eisenhower</h2>
                  <p className="text-xs text-slate-500">
                    Phân nhóm tự động theo calculatePriorityScore(): Q1 (≥80), Q2 (≥55), Q3 (≥40), Q4 (&lt;40)
                  </p>
                </div>

                <div className="grid grid-cols-1 gap-4 md:grid-cols-2">
                  {[
                    {
                      key: 'q1',
                      title: 'Q1: Quan trọng & Khẩn cấp',
                      subtitle: 'Điểm ≥ 80.0 — Làm ngay',
                      items: eisenhowerMatrix.q1,
                      border: 'border-rose-200',
                      header: 'bg-rose-50 text-rose-900',
                    },
                    {
                      key: 'q2',
                      title: 'Q2: Quan trọng & Không khẩn cấp',
                      subtitle: '55.0 ≤ Điểm < 80.0 — Lên lịch',
                      items: eisenhowerMatrix.q2,
                      border: 'border-indigo-200',
                      header: 'bg-indigo-50 text-indigo-900',
                    },
                    {
                      key: 'q3',
                      title: 'Q3: Không quan trọng & Khẩn cấp',
                      subtitle: '40.0 ≤ Điểm < 55.0 — Ủy quyền / Xử lý nhanh',
                      items: eisenhowerMatrix.q3,
                      border: 'border-amber-200',
                      header: 'bg-amber-50 text-amber-900',
                    },
                    {
                      key: 'q4',
                      title: 'Q4: Không quan trọng & Không khẩn cấp',
                      subtitle: 'Điểm < 40.0 — Cân nhắc loại bỏ',
                      items: eisenhowerMatrix.q4,
                      border: 'border-slate-200',
                      header: 'bg-slate-100 text-slate-900',
                    },
                  ].map((quad) => (
                    <div
                      key={quad.key}
                      className={`overflow-hidden rounded-2xl border bg-white ${quad.border}`}
                    >
                      <div className={`px-4 py-3 ${quad.header}`}>
                        <div className="flex items-center justify-between">
                          <h3 className="text-sm font-bold">{quad.title}</h3>
                          <span className="rounded-full bg-white/80 px-2 py-0.5 text-xs font-semibold">
                            {quad.items.length}
                          </span>
                        </div>
                        <p className="text-xs opacity-80">{quad.subtitle}</p>
                      </div>
                      <div className="space-y-2.5 p-4">
                        {quad.items.length === 0 ? (
                          <p className="text-xs italic text-slate-400">(Trống)</p>
                        ) : (
                          quad.items.map((act) => (
                            <div
                              key={act.id}
                              className="flex items-center justify-between rounded-xl border border-slate-100 bg-slate-50/70 px-3 py-2.5"
                            >
                              <div>
                                <div className="text-sm font-semibold text-slate-900">
                                  <span className="mr-1.5 font-mono text-xs text-slate-500">
                                    {act.id}
                                  </span>
                                  {act.title}
                                </div>
                                <div className="text-xs text-slate-500">
                                  {act.type} • {act.startTime}–{act.endTime}
                                </div>
                              </div>
                              <span className="rounded-lg bg-slate-900 px-2.5 py-1 font-mono text-xs font-bold text-white">
                                {calculatePriorityScore(act).toFixed(1)}
                              </span>
                            </div>
                          ))
                        )}
                      </div>
                    </div>
                  ))}
                </div>
              </div>
            )}

            {/* 3. POMODORO TIMER */}
            {activeTab === 'pomodoro' && (
              <div className="mx-auto max-w-2xl space-y-5">
                <div>
                  <h2 className="text-xl font-bold text-slate-900">PomodoroTimer</h2>
                  <p className="text-xs text-slate-500">
                    Hoàn thành phiên sẽ tự động cộng workDuration vào actualMinutesSpent của StudyTask / WorkTask
                  </p>
                </div>

                <div className="rounded-2xl border border-slate-200 bg-white p-6 shadow-2xs">
                  <div className="grid grid-cols-1 gap-4 sm:grid-cols-3">
                    <div className="sm:col-span-2">
                      <label className="mb-1 block text-xs font-medium text-slate-700">
                        Nhiệm vụ mục tiêu
                      </label>
                      <select
                        value={selectedTaskId}
                        onChange={(e) => setSelectedTaskId(e.target.value)}
                        className="w-full rounded-xl border border-slate-200 bg-slate-50 px-3 py-2.5 text-sm font-medium"
                      >
                        {pomodoroTasks.map((t) => (
                          <option key={t.id} value={t.id}>
                            [{t.id}] {t.title} ({t.type} • Đã tích lũy: {t.actualMinutesSpent || 0}m)
                          </option>
                        ))}
                      </select>
                    </div>
                    <div className="grid grid-cols-2 gap-2">
                      <div>
                        <label className="mb-1 block text-xs font-medium text-slate-700">Làm (phút)</label>
                        <input
                          type="number"
                          min="1"
                          max="120"
                          value={workDuration}
                          onChange={(e) => {
                            const val = Math.max(1, parseInt(e.target.value, 10) || 25);
                            setWorkDuration(val);
                            if (!isRunning && pomodoroMode === 'work') setSecondsLeft(val * 60);
                          }}
                          className="w-full rounded-xl border border-slate-200 px-2.5 py-2 text-sm"
                        />
                      </div>
                      <div>
                        <label className="mb-1 block text-xs font-medium text-slate-700">Nghỉ (phút)</label>
                        <input
                          type="number"
                          min="1"
                          max="60"
                          value={breakDuration}
                          onChange={(e) => {
                            const val = Math.max(1, parseInt(e.target.value, 10) || 5);
                            setBreakDuration(val);
                            if (!isRunning && pomodoroMode === 'break') setSecondsLeft(val * 60);
                          }}
                          className="w-full rounded-xl border border-slate-200 px-2.5 py-2 text-sm"
                        />
                      </div>
                    </div>
                  </div>

                  <div className="my-8 flex flex-col items-center justify-center rounded-2xl bg-slate-900 py-10 text-white">
                    <span className="rounded-full bg-white/10 px-3 py-1 text-xs font-semibold uppercase tracking-wider text-emerald-300">
                      {pomodoroMode === 'work' ? 'Phiên tập trung (Work)' : 'Nghỉ giải lao (Break)'}
                    </span>
                    <div className="mt-3 font-mono text-6xl font-bold tracking-tight sm:text-7xl">
                      {mm}:{ss}
                    </div>
                  </div>

                  <div className="flex flex-wrap items-center justify-center gap-3">
                    <button
                      type="button"
                      onClick={() => setIsRunning((r) => !r)}
                      className="inline-flex items-center gap-2 rounded-xl bg-slate-900 px-5 py-2.5 text-sm font-semibold text-white hover:bg-slate-800"
                    >
                      {isRunning ? <Pause className="h-4 w-4" /> : <Play className="h-4 w-4" />}
                      {isRunning ? 'Tạm dừng' : 'Bắt đầu'}
                    </button>
                    <button
                      type="button"
                      onClick={() => {
                        setIsRunning(false);
                        setSecondsLeft((pomodoroMode === 'work' ? workDuration : breakDuration) * 60);
                      }}
                      className="inline-flex items-center gap-2 rounded-xl border border-slate-200 px-4 py-2.5 text-sm font-semibold text-slate-700 hover:bg-slate-50"
                    >
                      <RotateCcw className="h-4 w-4" />
                      Đặt lại
                    </button>
                    <button
                      type="button"
                      onClick={handleCompletePomodoroSession}
                      className="inline-flex items-center gap-2 rounded-xl bg-emerald-600 px-5 py-2.5 text-sm font-semibold text-white hover:bg-emerald-700"
                    >
                      <Check className="h-4 w-4" />
                      Hoàn thành phiên (+{workDuration}m)
                    </button>
                  </div>
                </div>
              </div>
            )}

            {/* 4. NHẮC NHỞ (IRemindable) */}
            {activeTab === 'reminders' && (
              <div className="space-y-4">
                <div>
                  <h2 className="text-xl font-bold text-slate-900">Nhắc nhở (IRemindable)</h2>
                  <p className="text-xs text-slate-500">
                    Áp dụng cho StudyTask (-30 phút) và Event (-15 phút)
                  </p>
                </div>

                <div className="grid grid-cols-1 gap-3.5 md:grid-cols-2">
                  {reminders.map(({ activity: act, info }) => (
                    <div
                      key={act.id}
                      className="rounded-2xl border border-slate-200 bg-white p-4 shadow-2xs"
                    >
                      <div className="flex items-center justify-between gap-2">
                        <span className="rounded-md bg-indigo-50 px-2.5 py-1 font-mono text-xs font-bold text-indigo-700">
                          {info.reminderTime}
                        </span>
                        <span className="text-xs font-semibold text-slate-500">
                          -{info.offsetMinutes} phút • {act.type}
                        </span>
                      </div>
                      <h3 className="mt-2.5 text-sm font-bold text-slate-900">{act.title}</h3>
                      <p className="mt-1 text-xs leading-relaxed text-slate-600">{info.message}</p>
                    </div>
                  ))}
                </div>
              </div>
            )}

            {/* 5. LƯU / ĐỌC FILE (|) */}
            {activeTab === 'storage' && (
              <div className="space-y-4">
                <div className="flex flex-wrap items-center justify-between gap-2">
                  <div>
                    <h2 className="text-xl font-bold text-slate-900">FileStorageHandler (|)</h2>
                    <p className="text-xs text-slate-500">
                      Định dạng: Type|id|title|date|startTime|endTime|description|isCompleted|...
                    </p>
                  </div>
                  <div className="flex flex-wrap items-center gap-2">
                    <button
                      type="button"
                      onClick={() => setFileText(FileStorageHandler.saveToString(activities))}
                      className="inline-flex items-center gap-1.5 rounded-xl border border-slate-200 bg-white px-3 py-2 text-xs font-semibold text-slate-700 hover:bg-slate-50"
                    >
                      <RotateCcw className="h-3.5 w-3.5" />
                      Xuất lại từ danh sách
                    </button>
                    <button
                      type="button"
                      onClick={handleCopyFileText}
                      className="inline-flex items-center gap-1.5 rounded-xl border border-slate-200 bg-white px-3 py-2 text-xs font-semibold text-slate-700 hover:bg-slate-50"
                    >
                      <Copy className="h-3.5 w-3.5" />
                      Sao chép
                    </button>
                    <button
                      type="button"
                      onClick={handleDownloadFile}
                      className="inline-flex items-center gap-1.5 rounded-xl border border-slate-200 bg-white px-3 py-2 text-xs font-semibold text-slate-700 hover:bg-slate-50"
                    >
                      <Download className="h-3.5 w-3.5" />
                      Tải schedule_data.txt
                    </button>
                    <button
                      type="button"
                      onClick={handleImportFileText}
                      className="inline-flex items-center gap-1.5 rounded-xl bg-slate-900 px-4 py-2 text-xs font-semibold text-white hover:bg-slate-800"
                    >
                      <Upload className="h-3.5 w-3.5" />
                      Nạp vào lịch trình
                    </button>
                  </div>
                </div>

                <textarea
                  value={fileText}
                  onChange={(e) => setFileText(e.target.value)}
                  rows={10}
                  spellCheck={false}
                  className="w-full rounded-2xl border border-slate-200 bg-slate-950 p-4 font-mono text-xs leading-relaxed text-emerald-300 focus:border-slate-700 focus:outline-none"
                />

                {importReport && (
                  <div className="rounded-2xl border border-slate-200 bg-white p-4 text-xs">
                    <div className="font-semibold text-slate-900">
                      Kết quả nạp: {importReport.loadedCount} hoạt động hợp lệ.
                    </div>
                    {importReport.errors.length > 0 && (
                      <ul className="mt-2 list-disc space-y-1 pl-5 text-rose-700">
                        {importReport.errors.map((err, i) => (
                          <li key={i}>{err}</li>
                        ))}
                      </ul>
                    )}
                  </div>
                )}
              </div>
            )}
          </main>
        </div>
      </div>

      <AddActivityModal
        isOpen={isAddOpen}
        onClose={() => setIsAddOpen(false)}
        activities={activities}
        defaultDate={dateFilter === 'ALL' ? '15/12/2026' : dateFilter}
        onAdd={handleAddActivity}
      />
    </div>
  );
}