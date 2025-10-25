package com.example.democlalit.controllers;

import com.example.democlalit.entity.Credentional;
import com.example.democlalit.entity.Doctor;
import com.example.democlalit.entity.Meet;
import com.example.democlalit.service.DoctorService;
import lombok.RequiredArgsConstructor;
import org.springframework.http.HttpStatus;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;
import org.springframework.format.annotation.DateTimeFormat;

import java.time.LocalDate;
import java.util.List;

@RestController
@RequestMapping("/api/doctor")
@RequiredArgsConstructor
@CrossOrigin(origins = "http://localhost:3000")
public class DoctorController {

    private final DoctorService doctorService;

    @PostMapping("/login")
    public ResponseEntity<?> login(@RequestBody Credentional credentials) {
        try {
            Doctor loggedInDoctor = doctorService.loginAndGetDoctor(credentials.getUsername(), credentials.getPassword());
            return ResponseEntity.ok(loggedInDoctor);
        } catch (IllegalArgumentException e) {
            return ResponseEntity.status(HttpStatus.UNAUTHORIZED).body(e.getMessage());
        }
    }

    @GetMapping("/{doctorId}/meets")
    public ResponseEntity<List<Meet>> getAllMeetsForDoctor(@PathVariable int doctorId) {
        List<Meet> meets = doctorService.getAllMeetsForDoctor(doctorId);
        return ResponseEntity.ok(meets);
    }

    @GetMapping("/{doctorId}/meets/by-date")
    public ResponseEntity<List<Meet>> getMeetsForDoctorByDate(
            @PathVariable int doctorId,
            @RequestParam @DateTimeFormat(iso = DateTimeFormat.ISO.DATE) LocalDate date) {
        try {
            List<Meet> meets = doctorService.getMeetsForDoctorByDate(doctorId, date);
            return ResponseEntity.ok(meets);
        } catch (Exception e) {
            return ResponseEntity.badRequest().body(null);
        }
    }

    @DeleteMapping("/meets/{meetId}/cancel")
    public ResponseEntity<Void> cancelMeet(
            @PathVariable int meetId,
            @RequestParam int doctorId) {
        try {
            if (doctorService.cancelMeet(meetId, doctorId)) {
                return ResponseEntity.noContent().build();
            }
            return ResponseEntity.notFound().build();
        } catch (IllegalArgumentException e) {
            return ResponseEntity.status(HttpStatus.FORBIDDEN).build();
        }
    }
}