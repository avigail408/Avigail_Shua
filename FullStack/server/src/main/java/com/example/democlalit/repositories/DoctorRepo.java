package com.example.democlalit.repositories;

import com.example.democlalit.entity.Doctor;
import com.example.democlalit.entity.Doctor.DoctorType;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.data.jpa.repository.Query;
import org.springframework.data.repository.query.Param;

import java.time.LocalDateTime;
import java.util.List;

public interface DoctorRepo extends JpaRepository<Doctor, Integer> {

    List<Doctor> findByDoctorType(DoctorType type);
    List<Doctor> findBySeniorityGreaterThan(int years);
    List<Doctor> findByRatingsGreaterThanEqual(int rating);
    List<Doctor> findByNameContainingIgnoreCase(String name);


    @Query("SELECT d FROM Doctor d WHERE " +
            "(:name IS NULL OR lower(d.name) LIKE lower(concat('%', :name, '%'))) AND " +
            "(:doctorType IS NULL OR d.doctorType = :doctorType) AND " +
            "(:minSeniority IS NULL OR d.seniority >= :minSeniority) AND " +
            "(:minRating IS NULL OR d.ratings >= :minRating) AND " +
            "(:availableDateTime IS NULL OR d.id NOT IN (SELECT m.doctor.id FROM Meet m WHERE m.dateAndTime = :availableDateTime))")
    List<Doctor> searchDoctors(
            @Param("name") String name,
            @Param("doctorType") DoctorType doctorType,
            @Param("minSeniority") Integer minSeniority,
            @Param("minRating") Integer minRating,
            @Param("availableDateTime") LocalDateTime availableDateTime);


    @Query("SELECT d FROM Doctor d WHERE d.id NOT IN (" +
            "SELECT m.doctor.id FROM Meet m WHERE m.dateAndTime = :dateTime)")
    List<Doctor> findDoctorsAvailableAt(@Param("dateTime") LocalDateTime dateTime);
}